import os
import io
from PIL import Image
import tkinter as tk
from tkinter import filedialog, messagebox, ttk


class ImageCompressorApp:
    def __init__(self):
        self.root = tk.Tk()
        self.root.title("Оптимизатор изображений")
        self.root.geometry("500x400")

        # Настройки по умолчанию
        self.max_size_mb = tk.DoubleVar(value=3.0)
        self.max_resolution = tk.IntVar(value=1680)
        self.output_format = tk.StringVar(value="PNG")
        self.quality = tk.IntVar(value=85)

        self.create_widgets()

    def create_widgets(self):
        # Выбор файлов
        ttk.Label(self.root, text="Выберите изображения:").pack(pady=5)
        ttk.Button(self.root, text="Выбрать файлы", command=self.select_images).pack(pady=5)

        # Настройки
        ttk.Label(self.root, text="Настройки сжатия:").pack(pady=10)

        ttk.Label(self.root, text="Макс. размер (МБ):").pack()
        ttk.Scale(self.root, from_=0.1, to=10, variable=self.max_size_mb, orient='horizontal').pack()

        ttk.Label(self.root, text="Макс. разрешение:").pack()
        ttk.Combobox(self.root, textvariable=self.max_resolution,
                     values=[640, 1280, 1680, 1920, 2560]).pack()

        ttk.Label(self.root, text="Формат вывода:").pack()
        ttk.Combobox(self.root, textvariable=self.output_format,
                     values=["PNG", "JPEG"]).pack()

        ttk.Label(self.root, text="Качество (1-100):").pack()
        ttk.Scale(self.root, from_=1, to=100, variable=self.quality, orient='horizontal').pack()

        # Кнопка обработки
        ttk.Button(self.root, text="Начать сжатие", command=self.start_compression).pack(pady=20)

        # Прогресс-бар
        self.progress = ttk.Progressbar(self.root, orient='horizontal', length=300, mode='determinate')
        self.progress.pack(pady=10)

        # Лог
        self.log = tk.Text(self.root, height=8, state='disabled')
        self.log.pack(fill='x', padx=10, pady=5)

    def log_message(self, msg):
        self.log.config(state='normal')
        self.log.insert('end', msg + '\n')
        self.log.see('end')
        self.log.config(state='disabled')
        self.root.update()

    def select_images(self):
        self.input_paths = filedialog.askopenfilenames(
            title="Выберите изображения",
            filetypes=[("Изображения", "*.jpg;*.jpeg;*.png"), ("Все файлы", "*.*")]
        )
        self.log_message(f"Выбрано файлов: {len(self.input_paths)}")

    def resize_with_aspect(self, img, max_size):
        width, height = img.size
        if max(width, height) <= max_size:
            return img

        ratio = min(max_size / width, max_size / height)
        new_size = (int(width * ratio), int(height * ratio))
        return img.resize(new_size, Image.LANCZOS)

    def optimize_image(self, img, max_size_bytes, quality, output_format):
        buffer = io.BytesIO()

        # Подбираем оптимальное качество
        for q in range(quality, 10, -5):
            buffer.seek(0)
            buffer.truncate()

            save_kwargs = {
                'format': output_format,
                'quality': q,
                'optimize': True
            }

            if output_format == 'JPEG' and img.mode == 'RGBA':
                img = img.convert('RGB')

            img.save(buffer, **save_kwargs)

            if buffer.tell() <= max_size_bytes:
                break

        return buffer

    def process_single_image(self, input_path, output_dir):
        try:
            with Image.open(input_path) as img:
                # Изменение размера
                img = self.resize_with_aspect(img, self.max_resolution.get())

                # Оптимизация
                max_size_bytes = self.max_size_mb.get() * 1024 * 1024
                buffer = self.optimize_image(
                    img,
                    max_size_bytes,
                    self.quality.get(),
                    self.output_format.get()
                )

                # Сохранение
                base_name = os.path.splitext(os.path.basename(input_path))[0]
                ext = '.jpg' if self.output_format.get() == 'JPEG' else '.png'
                output_path = os.path.join(output_dir, f"{base_name}_optimized{ext}")

                with open(output_path, 'wb') as f:
                    f.write(buffer.getvalue())

                return True, output_path
        except Exception as e:
            return False, str(e)

    def start_compression(self):
        if not hasattr(self, 'input_paths') or not self.input_paths:
            messagebox.showerror("Ошибка", "Сначала выберите изображения!")
            return

        output_dir = filedialog.askdirectory(title="Выберите папку для сохранения")
        if not output_dir:
            return

        self.progress['maximum'] = len(self.input_paths)
        self.progress['value'] = 0

        success_count = 0
        for i, input_path in enumerate(self.input_paths, 1):
            self.progress['value'] = i
            self.log_message(f"Обработка {i}/{len(self.input_paths)}: {os.path.basename(input_path)}...")

            success, result = self.process_single_image(input_path, output_dir)
            if success:
                self.log_message(f"Успешно: {os.path.basename(result)}")
                success_count += 1
            else:
                self.log_message(f"Ошибка: {result}")

            self.root.update()

        messagebox.showinfo(
            "Готово",
            f"Обработано {success_count}/{len(self.input_paths)} файлов.\n"
            f"Сохранено в: {output_dir}"
        )


if __name__ == "__main__":
    app = ImageCompressorApp()
    app.root.mainloop()