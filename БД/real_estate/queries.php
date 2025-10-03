<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Запросы к базе данных</title>
</head>
<body>
    <h1>Выберите запрос для выполнения:</h1>
    
    <!-- Кнопки для выбора запросов -->
    <form action="process_queries.php" method="POST">
        <button type="submit" name="query" value="query1">Запрос 1: Арендаторы, арендущие у владельца Игната Александровича</button><br><br>
        <button type="submit" name="query" value="query2">Запрос 2: Все сделки на определенную дату</button><br><br>
    </form>

    <!-- Форма для ввода данных для запроса 3 -->
    <h2>Запрос 3: Арендаторы по адресу</h2>
    <form action="process_queries.php" method="POST">
        <label for="address">Введите адрес недвижимости:</label>
        <input type="text" id="address" name="address" required>
        <button type="submit" name="query" value="query3">Запросить арендаторов</button>
    </form>
    
    <!-- Вывод результатов запросов -->
    <?php
    if (isset($_GET['result'])) {
        echo "<h3>Результаты:</h3>";
        echo $_GET['result']; // Выводим результат запроса
    }
    ?>
</body>
</html>
