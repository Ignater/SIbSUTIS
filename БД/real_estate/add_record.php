<?php
// Подключение к базе данных
$conn = new mysqli('localhost', 'root', '', 'real_estate');
if ($conn->connect_error) {
    die("Ошибка подключения: " . $conn->connect_error);
}

// Определяем выбранную таблицу
$table = isset($_GET['table']) ? $_GET['table'] : '';
if (!$table) {
    echo "Таблица не выбрана.";
    exit;
}

// Задаем поля для каждой таблицы
$fields = [
    'owners' => [
        'Имя владельца' => 'text',
        'Телефон' => 'text'
    ],
    'properties' => [
        'Адрес' => 'text',
        'Цена' => 'number',
        'Классификация недвижимости' => ['Жилая', 'Коммерческая', 'Земельный участок'], // Выпадающий список
        'Владелец' => 'select'
    ],
    'tenants' => [
        'Имя арендатора' => 'text',
        'Контактный номер' => 'text'
    ],
    'deals' => [
        'Недвижимость' => 'select',
        'Владелец' => 'select',
        'Арендатор' => 'select',
        'Дата сделки' => 'date',
        'Сумма сделки' => 'number'
    ]
];

// Проверяем, есть ли структура для выбранной таблицы
if (!array_key_exists($table, $fields)) {
    echo "Неверная таблица.";
    exit;
}
?>

<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Добавить запись в таблицу <?php echo $table; ?></title>
</head>
<body>
    <h1>Добавить запись в таблицу: <?php echo $table; ?></h1>
    <form action="process_add.php" method="POST">
        <input type="hidden" name="table" value="<?php echo $table; ?>">

        <?php
        // Генерация полей ввода для выбранной таблицы
        foreach ($fields[$table] as $label => $type) {
            echo "<label>$label:</label>";

            // Обработка выпадающего списка для "Классификация недвижимости"
            if (is_array($type)) {
                echo "<select name='" . strtolower(str_replace(' ', '_', $label)) . "'>";
                foreach ($type as $option) {
                    echo "<option value='$option'>$option</option>";
                }
                echo "</select>";
            }
            // Обработка выпадающих списков для связанных таблиц
            elseif ($type === 'select') {
                // Определяем связную таблицу и поле для отображения
                if ($label === 'Владелец') {
                    $related_table = 'owners';
                    $id_field = 'owner_id';
                    $display_field = 'name';
                } elseif ($label === 'Недвижимость') {
                    $related_table = 'properties';
                    $id_field = 'property_id';
                    $display_field = 'address';
                } elseif ($label === 'Арендатор') {
                    $related_table = 'tenants';
                    $id_field = 'tenant_id';
                    $display_field = 'name';
                }

                // Выполняем запрос к связной таблице
                $query = "SELECT $id_field, $display_field FROM $related_table";
                $result = $conn->query($query);

                // Проверяем успешность запроса
                if (!$result) {
                    die("Ошибка выполнения запроса: " . $conn->error);
                }

                // Генерируем выпадающий список
                echo "<select name='" . strtolower(str_replace(' ', '_', $label)) . "'>";
                while ($row = $result->fetch_assoc()) {
                    echo "<option value='" . $row[$id_field] . "'>" . $row[$display_field] . "</option>";
                }
                echo "</select>";
            }
            // Поля ввода
            else {
                $input_type = $type === 'number' ? 'number' : 'text';
                echo "<input type='$input_type' name='" . strtolower(str_replace(' ', '_', $label)) . "' required>";
            }

            echo "<br>";
        }
        ?>

        <button type="submit">Добавить запись</button>
    </form>
</body>
</html>
