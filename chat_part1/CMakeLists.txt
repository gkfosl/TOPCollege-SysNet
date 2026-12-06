# Подпроект "Чат, часть 1": сервер получает и выводит сообщения от нескольких клиентов
project(chat_part1)

find_package(Threads REQUIRED)

add_executable(chat1_server
    server.cpp
)
target_link_libraries(chat1_server Threads::Threads)

add_executable(chat1_client
    client.cpp
)