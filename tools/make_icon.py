import struct, os

size = 64
pixels = []
for y in range(size):
    for x in range(size):
        dx = x - 32
        dy = y - (63 - y - 0)  # placeholder
        dx = x - 32
        dy = y - 32
        d = (dx*dx + dy*dy) ** 0.5
        r,g,b,a = 18, 24, 38, 255
        if d < 28:
            t = 1 - d/28
            r = int(r + (255- r)*t*0.25)
            g = int(g + (120- g)*t*0.15)
            b = int(b + (60 - b)*t*0.10)
        if (abs(dx) < 2 and 10 < abs(dy) < 26) or (abs(dy) < 2 and 10 < abs(dx) < 26):
            r,g,b = 255, 122, 24
        if 22 < d < 25:
            r,g,b = 255, 70, 60
        if abs(abs(dx) - abs(dy)) < 2.2 and d < 14:
            r,g,b = 255, 245, 235
        if d < 3:
            r,g,b = 255, 45, 85
        pixels.append((b,g,r,a))

row_bytes = size * 4
bmp_pixels = b''
for y in range(size-1, -1, -1):
    for x in range(size):
        b,g,r,a = pixels[y*size + x]
        bmp_pixels += struct.pack('<BBBB', b,g,r,a)
mask_row = ((size + 31)//32)*4
mask = (b'\x00' * mask_row) * size
bmp_header = struct.pack('<IiiHHIIiiII', 40, size, size*2, 1, 32, 0, len(bmp_pixels)+len(mask), 0, 0, 0, 0)
img_data = bmp_header + bmp_pixels + mask
ico_header = struct.pack('<HHH', 0, 1, 1)
entry = struct.pack('<BBBBHHII', 64, 64, 0, 0, 1, 32, len(img_data), 6+16)
out = ico_header + entry + img_data
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
path = os.path.join(root, 'assets', 'icon.ico')
os.makedirs(os.path.dirname(path), exist_ok=True)
open(path,'wb').write(out)
print('ok', len(out), path)
