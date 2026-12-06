// Это реализация сервера. Для него необходимо:
// - создать сокет (теперь это делает конструктор TcpServer)
// - закрепить сетевой адрес за сокетом
// - начать прослушивание сокета
// - принять соединение
// - читать/писать данные по сокету принятного соединения

#include <tcp_socket.hpp>

#include <iostream>
#include <string>
#include <exception>

int main()
{
    Startup();

    try
    {
        // Создаем сервер, сокет внутри создается автоматически (RAII)
        TcpServer server;

        // Задаем адрес сервера, по которому будет закреплен сокет
        // Например, 127.0.0.1:12345
        // По хорошему, этот адрес должен быть не петлей, но для теста сойдет
        std::string address = "127.0.0.1";
        unsigned short port = 12345;

        // Закрепляем сокет сервера за переданным адресом
        server.Bind(address, port);

        // Прослушиваем сокет на наличие ожидающих обработки подключений
        server.Listen(1);

        std::cout << "Started listening connections on " << address << ":" << port << std::endl;

        // Принимаем подключение, если оно есть, а если его нет - просто блокируемся и ждем
        TcpSocket client = server.Accept();

        while (true)
        {
            // Принимаем данные с клиента
            std::string data = client.Receive();
            if (data.empty())
            {
                break;
            }

            std::cout << data << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        // Любая ошибка сокета: сокеты уже закрыты деструкторами
        std::cerr << e.what() << std::endl;
        Cleanup();
        return 1;
    }

    // Сокеты закрываются автоматически при выходе из блока try
    Cleanup();
    return 0;
}