
<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Агентство недвижимости</title>
</head>
<body>
    <h1>Добро пожаловать в Агентство недвижимости</h1>

    <!-- Главное меню -->

    <!-- Раздел для добавления записи -->
    <h2>Добавить запись</h2>
    <form action="add_record.php" method="GET">
        <label for="table">Выберите таблицу для добавления:</label>
        <select name="table" id="table" required>
            <option value="owners">Владельцы</option>
            <option value="properties">Недвижимость</option>
            <option value="tenants">Арендаторы</option>
            <option value="deals">Сделки</option>
        </select>
        <button type="submit">Перейти к добавлению</button>
    </form>

    <!-- Раздел для просмотра записей -->
    <h2>Просмотр записей</h2>
    <form action="view_records.php" method="GET">
        <label for="table">Выберите таблицу для просмотра:</label>
        <select name="table" id="table" required>
            <option value="owners">Владельцы</option>
            <option value="properties">Недвижимость</option>
            <option value="tenants">Арендаторы</option>
            <option value="deals">Сделки</option>
        </select>
        <button type="submit">Просмотреть записи</button>
    </form>
 
	<ul>
        <li><a href="queries.php">Запросы</a></li>
    </ul>

</body>
</html>
