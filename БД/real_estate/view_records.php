<?php
if (isset($_GET['table'])) {
    $table = $_GET['table'];
} else {
    die("Таблица не выбрана. Вернитесь на главную страницу и выберите таблицу.");
}

// Русские названия таблиц и полей
$table_names = [
    'owners' => 'Владельцы',
    'properties' => 'Недвижимость',
    'buyers' => 'Покупатели',
    'agents' => 'Агенты'
];

$field_names = [
    'owners' => [
        'owner_id' => 'ID владельца',
        'name' => 'Имя владельца',
        'phone' => 'Телефон владельца'
    ],
    'properties' => [
        'property_id' => 'ID недвижимости',
        'address' => 'Адрес',
        'price' => 'Цена',
        'owner_id' => 'Владелец',
        'type' => 'Классификация недвижимости'
    ],
    'buyers' => [
        'buyer_id' => 'ID покупателя',
        'name' => 'Имя покупателя',
        'phone' => 'Телефон покупателя'
    ],
    'agents' => [
        'agent_id' => 'ID агента',
        'name' => 'Имя агента',
        'phone' => 'Телефон агента'
    ]
];

// Подключение к базе данных
$host = 'localhost';
$user = 'root';
$password = ''; // Укажите ваш пароль MySQL
$dbname = 'real_estate';

$conn = new mysqli($host, $user, $password, $dbname);

if ($conn->connect_error) {
    die("Ошибка подключения: " . $conn->connect_error);
}

// Запрос данных из выбранной таблицы
$sql = "SELECT * FROM $table";
$result = $conn->query($sql);

if (!$result) {
    die("Ошибка выполнения запроса: " . $conn->error);
}

echo "<h1>Записи из таблицы '{$table_names[$table]}'</h1>";

if ($result->num_rows > 0) {
    echo "<table border='1'><tr>";

    // Выводим заголовки столбцов
    $fields = $result->fetch_fields();
    foreach ($fields as $field) {
        $field_label = $field_names[$table][$field->name] ?? $field->name;
        echo "<th>{$field_label}</th>";
    }
    echo "</tr>";

    // Выводим строки данных
    while ($row = $result->fetch_assoc()) {
        echo "<tr>";
        foreach ($row as $data) {
            echo "<td>{$data}</td>";
        }
        echo "</tr>";
    }
    echo "</table>";
} else {
    echo "Нет записей в таблице.";
}

$conn->close();
?>

<!-- Форма для выбора таблицы -->
<form action="view_records.php" method="get">
    <label for="table">Выберите таблицу для просмотра:</label>
    <select name="table" id="table" required>
        <option value="owners">Владельцы</option>
        <option value="properties">Недвижимость</option>
        <option value="tenants">Арендаторы</option>
        <option value="deals">Сделки</option>
    </select>
    <button type="submit">Перейти</button>
</form>
