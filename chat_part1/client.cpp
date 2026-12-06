// Клиент чата, часть 1:
// - подключается к серверу и отправляет свое имя
// - отправляет на сервер поток сообщений

#include <tcp_socket.hpp>

#include <iostream>
#include <string>
#include <exception>

int main()
{
    Startup();

    try
    {
        TcpClient client;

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
            std::cerr << "Error occured: wrong IP address format" << std::endl;
            Cleanup();
            return 1;
        }

        client.Connect(address, port);

        std::cout << "Enter your name:" << std::endl;
        std::string name;
        std::getline(std::cin, name);
        if (name.empty())
        {
            std::cerr << "Name must not be empty" << std::endl;
            Cleanup();
            return 1;
        }
        client.Send(name);

        std::cout << "Connected, start writing messages!" << std::endl;

        while (true)
        {
            // Вводим значения, пока не отправим Ctrl + D (Ctrl + C) или не введем .exit
            std::getline(std::cin, line);
            if (line == ".exit" || std::cin.eof())
            {
                break;
            }
            client.Send(line);
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        Cleanup();
        return 1;
    }

    Cleanup();
    return 0;
}