<?php
if ($_SERVER["REQUEST_METHOD"] == "POST") {
    $conn = new mysqli('localhost', 'root', '', 'real_estate');
    if ($conn->connect_error) {
        die("Ошибка подключения: " . $conn->connect_error);
    }

    $result = '';
    if (isset($_POST['query'])) {
        switch ($_POST['query']) {
            case 'query1':
                // Запрос 1: Арендаторы, арендующие у владельца
                $sql = "SELECT DISTINCT tenants.name AS tenant_name
						FROM deals
						JOIN tenants ON deals.tenant_id = tenants.tenant_id
						JOIN owners ON deals.owner_id = owners.owner_id
						WHERE owners.name = 'Игнат Александрович';";  // имя владельца
                $query_result = $conn->query($sql);
                if ($query_result->num_rows > 0) {
                    while ($row = $query_result->fetch_assoc()) {
                        $result .= "Арендатор: " . $row['tenant_name'] .  "<br>";
                    }
                } else {
                    $result = "Нет результатов для запроса 1.";
                }
                break;

            case 'query2':
                // Запрос 2: Все сделки на определенную дату
                $sql = "SELECT deals.date AS deal_date, properties.address AS property_address, tenants.name AS tenant_name, deals.price AS deal_price
                        FROM deals
                        JOIN properties ON deals.property_id = properties.property_id
                        JOIN tenants ON deals.tenant_id = tenants.tenant_id
                        WHERE deals.date = '2024-12-01';";  // нужная дата
                $query_result = $conn->query($sql);
                if ($query_result->num_rows > 0) {
                    while ($row = $query_result->fetch_assoc()) {
                        $result .= "Дата сделки: " . $row['deal_date'] . ", Адрес: " . $row['property_address'] . ", Арендатор: " . $row['tenant_name'] . ", Сумма сделки: " . $row['deal_price'] . "<br>";
                    }
                } else {
                    $result = "Нет результатов для запроса 2.";
                }
                break;

            case 'query3':
                // Запрос 3: Арендаторы по адресу
                $address = $_POST['address'];
                if (empty($address)) {
                    $result = "Пожалуйста, введите адрес.";
                } else {
                    $sql = "SELECT tenants.name AS tenant_name, properties.address AS property_address
                            FROM tenants
                            JOIN deals ON tenants.tenant_id = deals.tenant_id
                            JOIN properties ON deals.property_id = properties.property_id
                            WHERE properties.address = ?";
                    $stmt = $conn->prepare($sql);
                    $stmt->bind_param("s", $address);
                    $stmt->execute();
                    $query_result = $stmt->get_result();
                    if ($query_result->num_rows > 0) {
                        while ($row = $query_result->fetch_assoc()) {
                            $result .= "Арендатор: " . $row['tenant_name'] . ", Адрес: " . $row['property_address'] . "<br>";
                        }
                    } else {
                        $result = "Не найдено арендаторов для указанного адреса.";
                    }
                    $stmt->close();
                }
                break;
        }
    }

    // Перенаправление на страницу с результатом
    header("Location: queries.php?result=" . urlencode($result));
    exit();
}
?>
