#include <stddef.h>
#include "hellforge_mod.h"

#define DREADCONE_GROUP "primexus/dreadcone/dreadcone"
#define HARVESTER_ENTITY 0x965EAE5A51ACDD4Aull

static const HfEntityPart dreadconeParts[] = {
    {"UnitComponentData", HF_ENTITY_SHREDDER_TANK},
    {"HealthComponentData", HF_ENTITY_SHREDDER_TANK},
    {"AiEnemyComponentData", HF_ENTITY_SHREDDER_TANK},
    {"LocomotionComponentData", HF_ENTITY_SHREDDER_TANK},
    {"SensorEyeComponentData", HF_ENTITY_SHREDDER_TANK},
    {"SquadTransportFormationComponentData", HF_ENTITY_SHREDDER_TANK},
    {"StatusEffectReceiverComponentData", HF_ENTITY_SHREDDER_TANK},
    {"BehaviorComponentData", HF_ENTITY_SHREDDER_TANK},
    {0}
};

static const HfSet dreadconeSet[] = {
    {HF_FIELD(Unit, scale_min), HF_F32(3.0f)},
    {0}
};

static const HfEntityDef dreadconeDef = {
    .size = sizeof(HfEntityDef),
    .name = "primexus/dreadcone/entity",
    .base = HARVESTER_ENTITY,
    .unit = "primexus/dreadcone/model",
    .set = dreadconeSet,
    .parts = dreadconeParts,
    .title = "Dreadcone",
};

HF_MOD_EXPORT int hellforge_mod_init(const HfApi* hf, HfMod* mod)
{
    if (hf->version < 17 || hf->size < offsetof(HfApi, add_enemy_squad) + sizeof hf->add_enemy_squad) return 1;

    HfRef dreadcone = hf->register_entity(mod, &dreadconeDef);
    if (!dreadcone) return 1;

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
    return hf->add_enemy_squad(mod, &patrol);
}
