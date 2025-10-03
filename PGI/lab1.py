from PIL import Image
import numpy as np

def save(img, filename):
    img.save(f"output/{filename}.bmp", "BMP")

if __name__ == "__main__":
    filename = "CAT16"
    img = Image.open(f"input/{filename}.bmp")
    print(f"Формат: {img.format}\nРазмер: {img.size}\nЦветовая модель: {img.mode}")
    img_matrix = np.asarray(img.convert("RGB"))
    img_matrix_average = np.copy(img_matrix)
    img_matrix_average2 = np.copy(img_matrix)

    for row in range(img.height):
        for col in range(img.width):
            r, g, b = map(int, img_matrix[row, col])
            average = int(r + g + b) / 3
            average2 = int((0.299 * r + 0.587 * g + 0.114 * b)) / 3
            img_matrix_average[row, col] = [average] * 3
            img_matrix_average2[row, col] = [average2] * 3

    new_img = Image.fromarray(img_matrix_average, 'RGB')
    save(new_img, f"{filename}_gray")
    new_img.show()

    new_img = Image.fromarray(img_matrix_average2, 'RGB')
    save(new_img, f"{filename}_gray2")
    new_img.show()