#include <stddef.h>
#include <math.h>
#include <stdbool.h>
#include <stdatomic.h>
#include <string.h>
#include "hellforge_mod.h"

#define DREADCONE_GROUP "primexus/dreadcone/dreadcone"
#define VK_F7 0x76u

typedef struct HfDebugSpawnRequest
{
    uint32_t active;
    uint32_t network;
    float pose[16];
    void* context;
    uint64_t reserved;
} HfDebugSpawnRequest;

_Static_assert(offsetof(HfDebugSpawnRequest, context) == 0x48, "unexpected spawn request layout");
_Static_assert(sizeof(HfDebugSpawnRequest) == 0x58, "unexpected spawn request size");

static atomic_bool debugSpawnPending = ATOMIC_VAR_INIT(false);
static uint64_t dreadconeResource;

static int CloseDebugScreen(void* user, const HfDraw* draw, const HfInput* input, float dt)
{
    (void)user;
    (void)draw;
    (void)input;
    (void)dt;
    return 0;
}

static void DebugScreenOpened(void* user, int open)
{
    (void)user;
    if (open) atomic_store_explicit(&debugSpawnPending, true, memory_order_release);
}

static uint32_t LocalAvatarNetwork(HfMod* mod)
{
    HfPlayerManager* players = hf_global_PlayerManager(mod);
    HfLocalUser* local = hf_global_LocalUser(mod);
    if (players == NULL || local == NULL) return 0x7FFFu;

    const uint8_t* bytes = (const uint8_t*)players;
    uint32_t count = players->count < 4 ? players->count : 4;
    for (uint32_t i = 0; i < count; i++)
    {
        uint64_t peer;
        uint32_t lifecycle;
        memcpy(&peer, bytes + 0x2C8 + 0x38 * i, sizeof peer);
        memcpy(&lifecycle, bytes + 0x2E0 + 0x38 * i, sizeof lifecycle);
        if (peer != local->peer || lifecycle != 3) continue;

        uint32_t network;
        memcpy(&network, bytes + 0x3A8 + 0x20 * i, sizeof network);
        return network;
    }
    return 0x7FFFu;
}

static uint32_t UnitForNetwork(HfMod* mod, uint32_t network)
{
    HfHealthManager* health = hf_global_HealthManager(mod);
    if (health == NULL || health->descriptors == NULL) return UINT32_MAX;

    void** descriptors = (void**)health->descriptors;
    for (uint32_t i = 0; i < health->count; i++)
    {
        const uint8_t* descriptor = (const uint8_t*)descriptors[i];
        if (descriptor == NULL) continue;

        uint32_t descriptorNetwork;
        memcpy(&descriptorNetwork, descriptor + 16, sizeof descriptorNetwork);
        if (descriptorNetwork != network) continue;

        uint32_t unit;
        memcpy(&unit, descriptor + 12, sizeof unit);
        return unit;
    }
    return UINT32_MAX;
}

static void SpawnOnRequest(HfMod* mod, float dt, void* user)
{
    (void)dt;
    (void)user;
    if (!atomic_exchange_explicit(&debugSpawnPending, false, memory_order_acq_rel)) return;

    const HfApi* hf = HF_API(mod);
    HfSession session = {0};
    hf->session(mod, &session);
    if (session.role != HF_SESSION_SOLO || hf->game_state(mod) != HF_STATE_MISSION)
    {
        hf->log(mod, "F7 Dreadcone spawn requires a solo mission.");
        return;
    }

    HfFn_RequestEntitySpawn requestEntitySpawn = hf_fn_RequestEntitySpawn(mod);
    HfFn_UnitWorldPose unitWorldPose = hf_fn_UnitWorldPose(mod);
    if (requestEntitySpawn == NULL || unitWorldPose == NULL)
    {
        hf->log(mod, "F7 Dreadcone spawn unavailable: HellForge did not map the required game functions.");
        return;
    }

    uint32_t avatarNetwork = LocalAvatarNetwork(mod);
    uint32_t unit = avatarNetwork == 0x7FFFu ? UINT32_MAX : UnitForNetwork(mod, avatarNetwork);
    if (unit == UINT32_MAX)
    {
        hf->log(mod, "F7 Dreadcone spawn unavailable: could not find the local Helldiver.");
        return;
    }

    const float* avatarPose = unitWorldPose(unit, 0);
    if (avatarPose == NULL)
    {
        hf->log(mod, "F7 Dreadcone spawn unavailable: the local Helldiver has no world pose.");
        return;
    }

    HfDebugSpawnRequest request = {0};
    request.active = 1;
    request.network = 0x7FFFu;
    memcpy(request.pose, avatarPose, sizeof request.pose);
    request.pose[12] += request.pose[4] * 12.0f;
    request.pose[13] += request.pose[5] * 12.0f;
    request.pose[14] += request.pose[6] * 12.0f;
    for (size_t i = 0; i < sizeof request.pose / sizeof request.pose[0]; i++)
    {
        if (!isfinite(request.pose[i]))
        {
            hf->log(mod, "F7 Dreadcone spawn unavailable: the local Helldiver pose is invalid.");
            return;
        }
    }

    _Alignas(16) uint8_t spawnContext[0x8A0] = {0};
    request.context = spawnContext;
    uint32_t entity = 0;
    if (requestEntitySpawn(&entity, dreadconeResource, &request) == NULL || entity == 0)
    {
        hf->log(mod, "F7 Dreadcone spawn failed: the game refused the experimental spawn request.");
        return;
    }
    hf->log(mod, "F7 Dreadcone spawn request created entity %u.", entity);
}

/* The Shredder Tank is a temporary stand-in for the custom fortress entity. */
static const HfEntityDef dreadconeDef = {
    .size = sizeof(HfEntityDef),
    .name = "primexus/dreadcone/entity",
    .base = HF_ENTITY_SHREDDER_TANK,
};

HF_MOD_EXPORT int hellforge_mod_init(const HfApi* hf, HfMod* mod)
{
    if (hf->version < 17 ||
        hf->size < offsetof(HfApi, add_enemy_squad) + sizeof hf->add_enemy_squad ||
        hf->size < offsetof(HfApi, add_screen) + sizeof hf->add_screen ||
        hf->size < offsetof(HfApi, on_game_thread) + sizeof hf->on_game_thread ||
        hf->size < offsetof(HfApi, session) + sizeof hf->session ||
        hf->size < offsetof(HfApi, game_state) + sizeof hf->game_state) return 1;

    HfRef dreadcone = hf->register_entity(mod, &dreadconeDef);
    if (!dreadcone) return 1;
    dreadconeResource = dreadcone;

    HfEnemy enemy = {sizeof enemy};
    enemy.name = "primexus/dreadcone/enemy";
    enemy.unit = dreadcone;
    enemy.factions = HF_ENEMY_AUTOMATONS;
    enemy.group = DREADCONE_GROUP;
    enemy.lowest_level = 8;
    enemy.cost = 120.0f;
    enemy.budget = 8.0f;
    enemy.alive_cap = 1;
    enemy.size_class = 3;
    enemy.flags = HF_ENEMY_ALWAYS_LOADED;
    for (int level = 8; level <= HF_ENEMY_LEVELS; level++) enemy.weights[level - 1] = 0.1f;
    if (hf->add_enemy(mod, &enemy)) return 1;

    HfEnemySquad patrol = {sizeof patrol};
    patrol.name = "primexus/dreadcone/patrol";
    patrol.factions = HF_ENEMY_AUTOMATONS;
    patrol.kind = HF_SQUAD_PATROL;
    patrol.members[0].group = DREADCONE_GROUP;
    patrol.members[0].count = 1;
    patrol.weight = 0.1f;
    patrol.lowest_level = 8;
    if (hf->add_enemy_squad(mod, &patrol)) return 1;

    HfScreen debugScreen = {sizeof debugScreen};
    debugScreen.name = "Dreadcone debug spawn";
    debugScreen.key = VK_F7;
    debugScreen.flags = HF_SCREEN_MODAL;
    debugScreen.draw = CloseDebugScreen;
    debugScreen.opened = DebugScreenOpened;
    if (!hf->add_screen(mod, &debugScreen)) return 1;
    if (hf_on_game_thread(mod, SpawnOnRequest, NULL)) return 1;

    hf->log(mod, "Dreadcone: entity %016llx; press F7 in a solo mission to attempt a local debug spawn.",
        (unsigned long long)dreadcone);
    return 0;
}
