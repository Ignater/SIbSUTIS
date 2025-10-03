from PIL import Image
import numpy as np

def median_cut(image, num_colors):
    pixels = np.array(image)
    h, w, d = pixels.shape
    pixels = pixels.reshape((-1, d))

    def recursive_cut(pixels, depth):
        if depth == 0:
            return np.mean(pixels, axis=0)
        r_range = np.ptp(pixels[:, 0])
        g_range = np.ptp(pixels[:, 1])
        b_range = np.ptp(pixels[:, 2])
        channel = np.argmax([r_range, g_range, b_range])
        pixels = pixels[pixels[:, channel].argsort()]
        mid = len(pixels) // 2
        return [
            recursive_cut(pixels[:mid], depth - 1),
            recursive_cut(pixels[mid:], depth - 1),
        ]

    palette = np.array(recursive_cut(pixels, int(np.log2(num_colors))))
    palette = palette.reshape((-1, 3))

    def find_closest_color(pixel, palette):
        return palette[np.argmin(np.linalg.norm(palette - pixel, axis=1))]

    new_pixels = np.array([find_closest_color(pixel, palette) for pixel in pixels])
    new_image = Image.fromarray(new_pixels.reshape((h, w, d)).astype('uint8'), 'RGB')
    return new_image

def main():
    input_image_path = 'input_image.bmp'
    output_image_path = 'output_image.bmp'

    image = Image.open(input_image_path)
    image.show(title="Original Image")

    reduced_image = median_cut(image, 256)
    reduced_image.show(title="Reduced Color Image")
    reduced_image.save(output_image_path)

if __name__ == "__main__":
    main()