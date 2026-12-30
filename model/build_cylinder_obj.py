from math import cos, pi, sin
from pathlib import Path


def main():
    segments = 24
    radius = 0.5
    height = 2.0
    vertices = []
    texcoords = []
    normals = []
    faces = []

    def add_face(corners, normal_values=None, uv_values=None):
        start = len(vertices) + 1
        for i, position in enumerate(corners):
            vertices.append(position)
            normals.append(normal_values[i])
            texcoords.append(uv_values[i])
        faces.append("f " + " ".join(f"{i}/{i}/{i}" for i in range(start, start + len(corners))))

    def point(index, z):
        angle = 2 * pi * index / segments
        return (radius * cos(angle), radius * sin(angle), z)

    def side_normal(index):
        angle = 2 * pi * index / segments
        return (cos(angle), sin(angle), 0)

    for i in range(segments):
        next_i = i + 1
        add_face(
            [point(i, 0), point(next_i, 0), point(next_i, height), point(i, height)],
            [side_normal(i), side_normal(next_i), side_normal(next_i), side_normal(i)],
            [
                (i / segments, 0),
                (next_i / segments, 0),
                (next_i / segments, 1),
                (i / segments, 1),
            ],
        )

    for i in range(segments):
        next_i = i + 1
        current = point(i, 0)
        following = point(next_i, 0)
        add_face(
            [(0, 0, 0), following, current],
            [(0, 0, -1)] * 3,
            [
                (0.5, 0.5),
                (0.5 + following[0], 0.5 + following[1]),
                (0.5 + current[0], 0.5 + current[1]),
            ],
        )

        current = point(i, height)
        following = point(next_i, height)
        add_face(
            [(0, 0, height), current, following],
            [(0, 0, 1)] * 3,
            [
                (0.5, 0.5),
                (0.5 + current[0], 0.5 + current[1]),
                (0.5 + following[0], 0.5 + following[1]),
            ],
        )

    lines = ["o DreadconeCylinder"]
    lines.extend("v {:.6f} {:.6f} {:.6f}".format(*value) for value in vertices)
    lines.extend("vt {:.6f} {:.6f}".format(*value) for value in texcoords)
    lines.extend("vn {:.6f} {:.6f} {:.6f}".format(*value) for value in normals)
    lines.extend(faces)

    output = Path(__file__).with_name("cylinder.obj")
    output.write_text("\n".join(lines) + "\n", encoding="ascii")
    print(f"Wrote {output}: {len(faces)} faces, {height:g} m tall, {2 * radius:g} m diameter")


if __name__ == "__main__":
    main()
