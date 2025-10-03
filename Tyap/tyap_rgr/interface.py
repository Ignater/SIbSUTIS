import io
import sys
from tkinter import *
from tkinter import filedialog
from tkinter import ttk
import json
from rgr import DFA

dfa = 0

root = Tk()  # создаем корневой объект - окно
root.title("Построение конструкций, задающих язык")     # устанавливаем заголовок окна
root.geometry("500x850+460+150")    # устанавливаем размеры окна
root.resizable(False, False)

infoFrame = Frame(root)

loadButton = ttk.Button(infoFrame, text="Загрузить")
loadButton.grid(row=0, column=0, padx=5, pady=5, sticky="w")

authorButton = ttk.Button(infoFrame, text="Автор")
authorButton.grid(row=0, column=1, padx=5, pady=5, sticky="w")

taskButton = ttk.Button(infoFrame, text="Тема")
taskButton.grid(row=0, column=2, padx=5, pady=5, sticky="w")

helpButton = ttk.Button(infoFrame, text="Справка")
helpButton.grid(row=0, column=3, padx=5, pady=5, sticky="w")

inputFrame = Frame(root)

alphabetLabel = ttk.Label(inputFrame, text = "Алфавит")
alphabetLabel.grid(row=0, column=0, padx=5, pady=5, sticky="w")
alphabetBox = ttk.Entry(inputFrame, width = 45)
alphabetBox.grid(row=0, column=1, padx=5, pady=5, sticky="w")

startSubstringLabel = ttk.Label(inputFrame, text = "Начальная подцепочка")
startSubstringLabel.grid(row=1, column=0, padx=5, pady=5, sticky="w")
startSubstringBox = ttk.Entry(inputFrame, width = 45)
startSubstringBox.grid(row=1, column=1, padx=5, pady=5, sticky="w")

endSubstringLabel = ttk.Label(inputFrame, text = "Конечная подцепочка")
endSubstringLabel.grid(row=2, column=0, padx=5, pady=5, sticky="w")
endSubstringBox = ttk.Entry(inputFrame, width = 45)
endSubstringBox.grid(row=2, column=1, padx=5, pady=5, sticky="w")

createButton = ttk.Button(inputFrame, text="Создать ДКА")
createButton.grid(row=3, column=0, padx=5, pady=5, sticky="w")
visualizeButton = ttk.Button(inputFrame, text="Показать граф", state=["disabled"])
visualizeButton.grid(row=3, column=1, padx=5, pady=5, sticky="w")

checkStringLabel = ttk.Label(inputFrame, text = "Строка для проверки")
checkStringLabel.grid(row=4, column=0, padx=5, pady=5, sticky="w")
checkStringBox = ttk.Entry(inputFrame, width = 45)
checkStringBox.grid(row=4, column=1, padx=5, pady=5, sticky="w")

checkButton = ttk.Button(inputFrame, text="Проверить строку", state=["disabled"])
checkButton.grid(row=5, column=1, padx=5, pady=5, sticky="w")

saveButton = ttk.Button(inputFrame, text="Сохранить результат", state=["disabled"])
saveButton.grid(row=6, column=1, padx=5, pady=5, sticky="w")

outputFrame = Frame(root)

transitonsLabel = ttk.Label(outputFrame, text = "Таблица переходов")
transitonsLabel.grid(row=1, column=0, padx=5, pady=5, sticky="w")

# Создаём контейнер для Text и Scrollbar
transitionsContainer = Frame(outputFrame)
transitionsContainer.grid(row=2, column=0, padx=5, pady=5, sticky="w")

transitionsBox = Text(transitionsContainer, width = 55, height = 15, wrap="none")
transitionsBox.pack(side=LEFT, fill=BOTH, expand=True)
transitionsBox.configure(state="disabled")

transitionsScrollbar = Scrollbar(transitionsContainer, orient=VERTICAL, command=transitionsBox.yview)
transitionsScrollbar.pack(side=RIGHT, fill=Y)
transitionsBox.configure(yscrollcommand=transitionsScrollbar.set)

stepsLabel = ttk.Label(outputFrame, text = "Шаги выполнения проверки")
stepsLabel.grid(row=3, column=0, padx=5, pady=5, sticky="w")

# Создаём контейнер для Text и Scrollbar
stepsContainer = Frame(outputFrame)
stepsContainer.grid(row=4, column=0, padx=5, pady=5, sticky="w")

stepsBox = Text(stepsContainer, width = 55, height = 15, wrap="none")
stepsBox.pack(side=LEFT, fill=BOTH, expand=True)
stepsBox.configure(state="disabled")

stepsScrollbar = Scrollbar(stepsContainer, orient=VERTICAL, command=stepsBox.yview)
stepsScrollbar.pack(side=RIGHT, fill=Y)
stepsBox.configure(yscrollcommand=stepsScrollbar.set)

def printToTextbox(textBox, text):
    textBox.configure(state="normal")
    textBox.delete("1.0", END)
    textBox.insert("1.0", text)
    textBox.configure(state="disabled")

def save_result():
    dfa.save_to_json()
    return

def load_configuration():
    # Открыть диалоговое окно для выбора файла
    filepath = filedialog.askopenfilename(
        title="Выберите файл конфигурации",
        filetypes=(("JSON файлы", "*.json"), ("Все файлы", "*.*"))
    )
    
    if not filepath:
        return  # Если пользователь закрыл окно, ничего не делать

    try:
        # Загрузка данных из JSON файла
        with open(filepath, 'r', encoding='utf-8') as file:
            config = json.load(file)

        # Установка значений в поля
        alphabet = config.get("alphabet", [])
        start_substring = config.get("start_substring", "")
        end_substring = config.get("end_substring", "")

        # Заполнение соответствующих полей
        alphabetBox.delete(0, "end")
        alphabetBox.insert(0, ", ".join(alphabet))

        startSubstringBox.delete(0, "end")
        startSubstringBox.insert(0, start_substring)

        endSubstringBox.delete(0, "end")
        endSubstringBox.insert(0, end_substring)

        print("Конфигурация успешно загружена")

    except Exception as e:
        print(f"Ошибка загрузки файла: {e}")

def open_info_window(title, text, geometry):
    # Создаём новое окно
    authorWindow = Toplevel(root)
    authorWindow.title(title) 
    authorWindow.geometry(geometry)
    
    # Добавляем текст в новое окно
    label = ttk.Label(authorWindow, text=text)
    label.pack(padx=20, pady=20)
    
    # Кнопка закрытия окна
    close_button = ttk.Button(authorWindow, text="Закрыть", command=authorWindow.destroy)
    close_button.pack(side="bottom", pady=10)

def create_DFA():
    alphabet_text = alphabetBox.get()
    alphabet = [char.strip() for char in alphabet_text.split(",")]

    start_substring = startSubstringBox.get()
    end_substring = endSubstringBox.get()

    output_stream = io.StringIO()
    sys.stdout = output_stream

    global dfa
    try:
        dfa = DFA(alphabet, start_substring, end_substring)
    except ValueError as e:
        error_output = output_stream.getvalue()
        printToTextbox(transitionsBox, error_output)
        sys.stdout = sys.__stdout__
        visualizeButton.configure(state=["disabled"])
        checkButton.configure(state=["disabled"])
        saveButton.configure(state=["disabled"])
        return
    
    dfa.transition_table()
    print("\n")
    dfa.print_transitions()

    transitions_table = output_stream.getvalue()

    sys.stdout = sys.__stdout__
    printToTextbox(transitionsBox, transitions_table)
    visualizeButton.configure(state=["enabled"])
    checkButton.configure(state=["enabled"])
    saveButton.configure(state=["enabled"])

def show_graph():
    dfa.visualize()

def check_string():
    output_stream = io.StringIO()
    sys.stdout = output_stream

    check_string = checkStringBox.get().strip()

    if check_string == "":
        printToTextbox(stepsBox, "Проверяемая строка не может быть пустой!")
        return
    
    dfa.check_string(checkStringBox.get().strip())

    check_result = output_stream.getvalue()

    sys.stdout = sys.__stdout__

    printToTextbox(stepsBox, check_result)
    
def main():
    createButton.configure(command=create_DFA)
    visualizeButton.configure(command=show_graph)
    checkButton.configure(command=check_string)
    saveButton.configure(command=save_result)
    loadButton.configure(command=load_configuration)
    authorButton.configure(command=lambda: open_info_window("Автор", "Автор: студент группы ИП-112 \nТрифонов Игнат", "400x200"))
    taskButton.configure(command=lambda: open_info_window("Тема", "Написать программу, которая по предложенному описанию языка построит\n"
                                                                    "детерминированный конечный автомат, распознающий этот язык,\n"
                                                                    "и проверит вводимые с клавиатуры цепочки на их принадлежность языку.\n"
                                                                    "Предусмотреть возможность поэтапного отображения на экране\n"
                                                                    "процесса проверки цепочек. Функция переходов ДКА может изображаться в\n"
                                                                    "виде таблицы и графа (выбор вида отображения посредством меню).\n\n"
                                                                    "Вариант задания языка (Вариант 2):\n"
                                                                    " - Алфавит\n"
                                                                    " - Начальная подцепочка\n"
                                                                    " - Конечная подцепочка\n",
                                                                    "500x300"))
    helpButton.configure(command=lambda: open_info_window("Справка","Пример входных данных:\n\n"
                                                                    "Алфавит: a,b,c\n"
                                                                    "Начальная подцепочка: ab\n"
                                                                    "Конечная подцепочка: bc\n\n"
                                                                    "Описание:\n"
                                                                    "- Алфавит — символы, из которых состоят строки языка (например: a,b,c).\n"
                                                                    "- Начальная подцепочка — фиксированная последовательность символов, \n"
                                                                    "которая должна быть в начале строк.\n"
                                                                    "- Конечная подцепочка — фиксированная последовательность символов,\n"
                                                                    "которая должна быть в конце строк.\n\n"
                                                                    "После ввода этих данных создайте ДКА и проверьте строки.",
                                                                    "500x300"))
    



    infoFrame.pack(side="top", anchor="w", fill="x", padx=5, pady=0)
    inputFrame.pack(side="top", anchor="w", fill="x", padx=5, pady=5)
    outputFrame.pack(side="top", anchor="w", fill="x", padx=5, pady=5)
    root.mainloop()
    
if __name__ == "__main__":
    main()    