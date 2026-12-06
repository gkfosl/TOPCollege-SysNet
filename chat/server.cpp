// Сервер чата с несколькими клиентами:
// - для каждого клиента запускается отдельный поток
// - первое сообщение клиента - его имя, дальше идет поток сообщений
// - сообщения выводятся на сервере и пересылаются всем остальным клиентам

#include <tcp_socket.hpp>

#include <algorithm>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include <exception>

// Список всех клиентов, он известен каждому потоку, поэтому защищен мьютексом
std::vector<std::shared_ptr<TcpSocket>> clients;
std::mutex clients_mutex;

// Функция потока, обслуживающего одного клиента
void HandleClient(std::shared_ptr<TcpSocket> self)
{
    // Первое сообщение - имя пользователя
    std::string name = self->Receive();
    if (!name.empty())
    {
        std::lock_guard<std::mutex> lock(clients_mutex);
        std::cout << name << " connected" << std::endl;
    }

    while (!name.empty())
    {
        std::string message = self->Receive(1024);
        if (message.empty())
        {
            break;
        }

        std::string text = name + ": " + message;

        // Выводим на сервере и отправляем всем, кроме текущего клиента
        std::lock_guard<std::mutex> lock(clients_mutex);
        std::cout << text << std::endl;
        for (auto& client : clients)
        {
            if (client != self)
            {
                client->Send(text);
            }
        }
    }

    // Клиент отключился - удаляем его из списка
    std::lock_guard<std::mutex> lock(clients_mutex);
    clients.erase(std::remove(clients.begin(), clients.end(), self), clients.end());
    std::cout << (name.empty() ? "Client" : name) << " disconnected" << std::endl;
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
            {
                std::lock_guard<std::mutex> lock(clients_mutex);
                clients.push_back(client);
            }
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