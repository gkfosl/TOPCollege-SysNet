# Подпроект "Чат": сервер и клиенты с использованием потоков
project(chat)

find_package(Threads REQUIRED)

add_executable(chat_server
    server.cpp
)
target_link_libraries(chat_server Threads::Threads)

add_executable(chat_client
    client.cpp
)
target_link_libraries(chat_client Threads::Threads)