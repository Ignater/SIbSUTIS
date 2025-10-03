<?php
// Подключение к базе данных
$conn = new mysqli('localhost', 'root', '', 'real_estate');
if ($conn->connect_error) {
    die("Ошибка подключения: " . $conn->connect_error);
}

// Получение выбранной таблицы
$table = $_POST['table'];
if (!$table) {
    die("Таблица не выбрана.");
}

// Маппинг русских названий полей на реальные названия в базе данных
$field_mapping = [
    'owners' => [
        'Имя_владельца' => 'name',
        'Телефон' => 'phone'
    ],
    'properties' => [
        'Адрес' => 'address',
        'Цена' => 'price',
        'Классификация_недвижимости' => 'type',
        'Владелец' => 'owner_id'
    ],
    'tenants' => [
        'Имя_арендатора' => 'name',
        'Контактный_номер' => 'phone' // Исправлено
    ],
    'deals' => [
        'Недвижимость' => 'property_id',
        'Владелец' => 'owner_id',
        'Арендатор' => 'tenant_id',
        'Дата_сделки' => 'date',
        'Сумма_сделки' => 'price'
    ]
];

// Проверка на существование маппинга для таблицы
if (!array_key_exists($table, $field_mapping)) {
    die("Неверная таблица.");
}

// Построение SQL-запроса для вставки данных
$columns = [];
$values = [];
foreach ($_POST as $field => $value) {
    if ($field === 'table') continue; // Пропускаем скрытое поле с таблицей
    if (!array_key_exists($field, $field_mapping[$table])) {
        die("Неверное поле: $field");
    }
    $columns[] = $field_mapping[$table][$field]; // Преобразуем название поля в реальное
    $values[] = "'" . $conn->real_escape_string($value) . "'"; // Экранируем значение
}

// Формируем SQL-запрос
$sql = "INSERT INTO $table (" . implode(", ", $columns) . ") VALUES (" . implode(", ", $values) . ")";

// Выполняем запрос
if ($conn->query($sql) === TRUE) {
    echo "Запись успешно добавлена.";
} else {
    die("Ошибка: " . $conn->error);
}

// Закрываем соединение
$conn->close();
?>
