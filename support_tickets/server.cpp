// Сервер заявок в техподдержку:
// - принимает подключение клиента
// - получает данные до закрытия соединения
// - десериализует заявку, выводит ее в консоль и дописывает в файл tickets.txt

#include <tcp_socket.hpp>
#include <ticket.hpp>

#include <fstream>
#include <iostream>
#include <string>
#include <exception>

// Выводит заявку в удобном виде в любой поток (консоль или файл)
void Print(std::ostream& out, const Ticket& t)
{
    out << "=== Support ticket ===" << std::endl;
    out << "Name:        " << t.name << std::endl;
    out << "Description: " << t.description << std::endl;
    out << "Priority:    " << t.priority << std::endl;
    out << "Time (h):    " << t.hours << std::endl;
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
        server.Listen(1);

        std::cout << "Started listening connections on " << address << ":" << port << std::endl;

        TcpSocket client = server.Accept();

        // Читаем данные, пока клиент не закроет соединение
        std::string data;
        while (true)
        {
            std::string part = client.Receive();
            if (part.empty())
            {
                break;
            }
            data += part;
        }

        // Десериализуем и выводим заявку
        Ticket ticket = Deserialize(data);
        Print(std::cout, ticket);

        // Дополнительно: дописываем заявку в файл
        std::ofstream file("tickets.txt", std::ios::app);
        Print(file, ticket);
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