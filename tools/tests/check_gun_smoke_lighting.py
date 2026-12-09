"""Check the ambient, red and blue captures from gun_smoke.lua on fake_start."""
import sys
from pathlib import Path

from PIL import Image, ImageStat


def red_minus_blue(path):
    with Image.open(path) as source:
        image = source.convert('RGB')
    # Both patches are on the brick backdrop. Only the middle one contains smoke.
    def bias(left, right):
        box = (round(left * image.width), round(.23 * image.height),
               round(right * image.width), round(.32 * image.height))
        red, _, blue = ImageStat.Stat(image.crop(box)).mean
        return red - blue

    return bias(.478, .524) - bias(.429, .45)


if __name__ == '__main__':
    ambient, red, blue = (red_minus_blue(Path(arg)) for arg in sys.argv[1:])
    print(f'Smoke red minus blue, relative to wall: ambient={ambient:.1f} red={red:.1f} blue={blue:.1f}')
    assert red > ambient + 15 and blue < ambient - 15, 'Smoke did not follow both lamps'
