from PIL import Image

img = Image.new("1", (384, 512), color=255)
pixels = img.load()

with open("out.bin", "rb") as f:
  f.seek(6)

  x = 0
  y = 0
  while True:
    line = f.read(390)
    if not line:
      break
    line = line[5:-1]
    for byte in line:
      print(f"({x}, {y}): {byte}")
      for i in range(8):
        bit = (byte >> i) & 1
        pixels[x, y+i] = 0 if bit else 255
      x += 1
    y += 8
    x = 0

img.save("output.bmp")
img.show()
