import sys
from PIL import Image

src = sys.argv[1]
dst = src.replace(".pgm", ".png")

img = Image.open(src)
img.save(dst)
print("Saved", dst, img.size)