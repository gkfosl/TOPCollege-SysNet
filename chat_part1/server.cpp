// Сервер чата, часть 1:
// - для каждого клиента запускается отдельный поток
// - первое сообщение клиента - его имя, дальше идет поток сообщений
// - имя и сообщения каждого клиента выводятся на экран сервера

#include <tcp_socket.hpp>

#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <exception>

// Вывод в консоль из разных потоков нужно синхронизировать
std::mutex cout_mutex;

// Функция потока, обслуживающего одного клиента
void HandleClient(std::shared_ptr<TcpSocket> client)
{
    // Первое сообщение - имя пользователя
    std::string name = client->Receive();
    if (name.empty())
    {
        return;
    }

    {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << name << " connected" << std::endl;
    }

    while (true)
    {
        std::string message = client->Receive(1024);
        if (message.empty())
        {
            break;
        }

        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << name << ": " << message << std::endl;
    }

    std::lock_guard<std::mutex> lock(cout_mutex);
    std::cout << name << " disconnected" << std::endl;
}

int main()
{
    Startup();

    try
    {
        TcpServer server;

        std::string address = "127.0.0.1";
        unsigned short port = 12345;

        server.Bind(address, port);
        server.Listen(5);

        std::cout << "Started listening connections on " << address << ":" << port << std::endl;

        // Принимаем подключения бесконечно (остановка по Ctrl + C)
        while (true)
        {
            auto client = std::make_shared<TcpSocket>(server.Accept());
            std::thread(HandleClient, client).detach();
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