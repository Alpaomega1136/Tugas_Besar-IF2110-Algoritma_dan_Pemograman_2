from PIL import Image
import os

ASCII_CHARS = "@%#*+=-:. "

def img_to_ascii(path, width=80):
    img = Image.open(path).convert("L")  # grayscale
    w, h = img.size
    ratio = h / w
    new_height = int(width * ratio * 0.55)

    img = img.resize((width, new_height))

    ascii_str = ""
    for y in range(new_height):
        for x in range(width):
            pixel = img.getpixel((x, y))
            index = pixel * len(ASCII_CHARS) // 256  # SAFE MAPPING
            ascii_str += ASCII_CHARS[index]
        ascii_str += "\n"

    return ascii_str

os.makedirs("badapple_frames", exist_ok=True)

files = sorted(os.listdir("frames"))

for file in files:
    if file.endswith(".png"):
        frame_num = int(file.split(".")[0])
        ascii_text = img_to_ascii("frames/" + file)

        with open(f"badapple_frames/{frame_num:05d}.txt", "w") as f:
            f.write(ascii_text)

print("Done converting frames!")
