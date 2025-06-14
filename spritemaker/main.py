from PIL import Image
import sys

image_path = sys.argv[1]
img = Image.open(image_path).convert("RGB")
width, height = img.size

white_threshold = 240
gray_tolerance = 5

def is_near_white(r, g, b):
    return r > white_threshold and g > white_threshold and b > white_threshold

def is_gray(r, g, b):
    return max(abs(r - g), abs(g - b), abs(r - b)) <= gray_tolerance

print("{")

for y in range(height):
    row = []
    for x in range(width):
        r, g, b = img.getpixel((x, y))
        if is_near_white(r, g, b) or is_gray(r, g, b):
            row.append("_")
        else:
            hex_color = f"0x{r:02x}{g:02x}{b:02x}"
            row.append(hex_color)
    print(f"\u007b{', '.join(row)},\u007d, ")
print("}")
