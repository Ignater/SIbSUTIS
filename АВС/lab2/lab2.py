import os

while True:
    path = input("Введите путь к директории, содержимое которого вы хотите узнать: ")

    if path == "exit":
        break

    try:
        files = os.listdir(path)
        print(f"Файлы директории '{path}':")
        for element in files:
            print(element)
        print()

    except FileNotFoundError:
        print(f"Директории '{path}' не существует")