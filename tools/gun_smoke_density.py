"""Bake four time sequences of advected smoke tracers. Run from the patch checkout."""
import math
import random
import struct
from pathlib import Path

SIZE = 40
FRAMES = 8
VARIANTS = 4


def plume(seed):
    rng = random.Random(seed)
    phases = [rng.uniform(-math.pi, math.pi) for _ in range(4)]
    tracers = []
    # Seed overlapping shear layers with a dilute core. A folded layer stays thin
    # when advected, producing a different silhouette from each view direction.
    for _ in range(6500):
        y = rng.gauss(-0.09, 0.25)
        angle = rng.uniform(-math.pi, math.pi)
        width = 0.31 + 0.10 * math.sin(5 * y + phases[0])
        radius = width * (rng.random() if rng.random() < 0.36 else rng.gauss(1, 0.12))
        x = radius * math.cos(angle) + 0.15 * math.sin(5 * y + phases[1])
        z = radius * math.sin(angle) + 0.13 * math.sin(6 * y + phases[2])
        tracers.append((x, y, z))

    for frame in range(FRAMES):
        field = [0.] * SIZE**3
        moved = []
        for x, y, z in tracers:
            # Compact quadratic splat with a smooth boundary on every atlas tile.
            coords = [(v * 0.5 + 0.5) * SIZE - 0.5 for v in (x, y, z)]
            ix, iy, iz = (math.floor(v + 0.5) for v in coords)
            edge = max(0., min(1., (1 - x*x - y*y - z*z) * 5))
            if edge and all(0 < i < SIZE - 1 for i in (ix, iy, iz)):
                weights = []
                for v, i in zip(coords, (ix, iy, iz)):
                    d = v - i
                    weights.append((0.5*(0.5-d)**2, 0.75-d*d, 0.5*(0.5+d)**2))
                for dz, wz in enumerate(weights[2], -1):
                    for dy, wy in enumerate(weights[1], -1):
                        row = ((iz + dz) * SIZE + iy + dy) * SIZE + ix - 1
                        for dx, wx in enumerate(weights[0]):
                            field[row + dx] += wx * wy * wz * edge

            # Cross-shears roll the tracer layers without sources or sinks in the
            # velocity field. Buoyant translation of the puff is handled in X-Ray.
            t = frame * 0.18
            x += 0.075 * math.sin(4.7*y + phases[0] + t) + 0.028 * math.sin(8*z + phases[3])
            z += 0.067 * math.sin(5*x + phases[2] - t) + 0.033 * math.sin(7*y + phases[1])
            y += 0.060 * math.sin(4*z + phases[1] + t) + 0.030 * math.sin(7*x + phases[3])
            moved.append((x, y, z))
        tracers = moved
        yield bytes(round(255 * (1 - math.exp(-v * 0.37))) for v in field)


def bake():
    atlas = bytearray(SIZE**3 * FRAMES * VARIANTS)
    width, height, depth = SIZE * VARIANTS, SIZE * 2, SIZE * (FRAMES // 2)
    for variant in range(VARIANTS):
        prev = None
        for frame, tile in enumerate(plume(910 + variant)):
            assert max(tile) > 160 and tile != prev
            prev = tile
            for z in range(SIZE):
                for y in range(SIZE):
                    src = (z * SIZE + y) * SIZE
                    dst = (((frame // 2 * SIZE + z) * height + frame % 2 * SIZE + y)
                           * width + variant * SIZE)
                    atlas[dst:dst+SIZE] = tile[src:src+SIZE]
    header = [124, 0x80100f, height, width, width, depth, 1, *([0]*11),
              32, 0x20000, 0, 8, 255, 0, 0, 0, 0x1008, 0x200000, 0, 0, 0]
    Path('gamedata/textures/bodycam/gun_smoke_density.dds').write_bytes(
        b'DDS ' + struct.pack('<31I', *header) + atlas)


if __name__ == '__main__':
    bake()
