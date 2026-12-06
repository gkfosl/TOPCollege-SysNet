# Подпроект "Заявки в техподдержку": клиент отправляет заявку, сервер ее выводит
project(support_tickets)

add_executable(support_server
    server.cpp
)

add_executable(support_client
    client.cpp
)