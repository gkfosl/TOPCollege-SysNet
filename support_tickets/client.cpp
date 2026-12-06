// Клиент заявок в техподдержку:
// - запрашивает у пользователя данные заявки
// - сериализует их в поток байт
// - отправляет на сервер

#include <tcp_socket.hpp>
#include <ticket.hpp>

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
        std::cout << "Connected!" << std::endl;

        // Запрашиваем данные заявки
        Ticket ticket;

        std::cout << "Applicant name:" << std::endl;
        std::getline(std::cin, ticket.name);

        std::cout << "Problem description:" << std::endl;
        std::getline(std::cin, ticket.description);

        // Числа вводим, пока не введем корректное значение
        while (true)
        {
            std::cout << "Priority [1 - low, 2 - medium, 3 - high]:" << std::endl;
            std::getline(std::cin, line);
            try
            {
                ticket.priority = std::stoi(line);
                if (ticket.priority >= 1 && ticket.priority <= 3)
                {
                    break;
                }
            }
            catch ( const std::exception& )
            {
            }
            if (std::cin.eof())
            {
                Cleanup();
                return 1;
            }
        }

        while (true)
        {
            std::cout << "Time to solve (hours, e.g. 2.5):" << std::endl;
            std::getline(std::cin, line);
            try
            {
                ticket.hours = std::stod(line);
                if (ticket.hours > 0)
                {
                    break;
                }
            }
            catch ( const std::exception& )
            {
            }
            if (std::cin.eof())
            {
                Cleanup();
                return 1;
            }
        }

        // Сериализуем заявку и отправляем на сервер
        client.Send(Serialize(ticket));
        std::cout << "Ticket sent!" << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        Cleanup();
        return 1;
    }

    // Сокет закрывается при выходе из блока try, сервер увидит конец данных
    Cleanup();
    return 0;
}