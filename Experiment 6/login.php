<?php
header("Content-Type: application/json");
header("Access-Control-Allow-Origin: *");
header("Access-Control-Allow-Methods: POST");

$data = json_decode(file_get_contents("php://input"), true);

$username = trim($data['username'] ?? '');
$password = trim($data['password'] ?? '');

if (empty($username) || empty($password)) {
    echo json_encode(["success" => false, "message" => "Please enter username and password"]);
    exit;
}

$jsonFile = 'users.json';

if (!file_exists($jsonFile)) {
    echo json_encode(["success" => false, "message" => "User database not found"]);
    exit;
}

$usersData = json_decode(file_get_contents($jsonFile), true);
$users = $usersData['users'] ?? [];

$found = false;

foreach ($users as $user) {
    if ($user['username'] === $username && $user['password'] === $password) {
        $found = true;
        break;
    }
}

if ($found) {
    echo json_encode([
        "success" => true,
        "message" => "Login Successful! Welcome, " . htmlspecialchars($username)
    ]);
} else {
    echo json_encode([
        "success" => false,
        "message" => "Invalid username or password!"
    ]);
}
?>