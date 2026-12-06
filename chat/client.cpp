// Клиент чата:
// - подключается к серверу и отправляет свое имя
// - в отдельном потоке асинхронно получает и выводит сообщения других клиентов
// - в основном потоке читает ввод и отправляет сообщения на сервер

#include <tcp_socket.hpp>

#include <atomic>
#include <iostream>
#include <string>
#include <thread>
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

        std::atomic<bool> running{true};

        // Поток, асинхронно получающий сообщения от сервера
        std::thread receiver([&client, &running]()
        {
            while (true)
            {
                std::string message = client.Receive(1024);
                if (message.empty())
                {
                    break;
                }
                std::cout << message << std::endl;
            }
            if (running)
            {
                std::cout << "Connection closed, press Enter to exit" << std::endl;
            }
            running = false;
        });

        while (running)
        {
            // Вводим значения, пока не отправим Ctrl + D (Ctrl + C) или не введем .exit
            std::getline(std::cin, line);
            if (line == ".exit" || std::cin.eof())
            {
                break;
            }
            if (running)
            {
                client.Send(line);
            }
        }

        // Останавливаем сокет, чтобы поток получения вышел из Receive, и ждем его
        running = false;
        client.Shutdown();
        receiver.join();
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