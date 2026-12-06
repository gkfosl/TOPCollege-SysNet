// Это реализация клиента. Для него необходимо:
// - создать сокет (теперь это делает конструктор TcpClient)
// - подключиться по адресу
// - читать/писать данные по сокету

#include <tcp_socket.hpp>

#include <iostream>
#include <string>
#include <exception>

int main()
{
    Startup();

    try
    {
        // Создаем клиента, сокет внутри создается автоматически (RAII)
        TcpClient client;

        // На этом этапе пользователь вводит адрес сервера, к которому нужно подключиться
        // Например, 127.0.0.1:25565
        std::cout << "Enter IP-address to connect to [xxx.xxx.xxx.xxx:ppppp]:" << std::endl;

        std::string line;
        std::getline(std::cin, line);

        std::string address;
        unsigned short port;
        try
        {
            size_t colon = line.find(':');
            if (colon == std::string::npos)
            {
                throw std::exception{};
            }
            address = line.substr(0, colon);
            port = static_cast<unsigned short>(std::stoi(line.substr(colon + 1)));
        }
        catch ( const std::exception& )
        {
            // Делаем защиту от дурачка, который неправильно ввел данные
            std::cerr << "Error occured: wrong IP address format" << std::endl;
            Cleanup();
            return 1;
        }

        // Подключаемся к серверу по заданному адресу
        client.Connect(address, port);

        std::cout << "Connected, start writing messages!" << std::endl;

        while (true)
        {
            // Вводим значения, пока не отправим Ctrl + D (Ctrl + C) или не введем .exit
            std::getline(std::cin, line);
            if (line == ".exit" || std::cin.eof())
            {
                break;
            }

            // Отправляем данные на сервер
            client.Send(line);
        }
    }
    catch (const std::exception& e)
    {
        // Любая ошибка сокета: сокет уже закрыт деструктором
        std::cerr << e.what() << std::endl;
        Cleanup();
        return 1;
    }

    // Сокет закрывается автоматически при выходе из блока try
    Cleanup();
    return 0;
}