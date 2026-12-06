// Клиент игры "Камень-ножницы-бумага":
// - подключается к серверу
// - отправляет свой жест
// - ждет от сервера результат: win / lose / draw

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
        std::cout << "Connected!" << std::endl;

        // Вводим жест, пока не введем допустимый
        std::string choice;
        while (choice != "r" && choice != "s" && choice != "p")
        {
            std::cout << "Your choice [r - rock, s - scissors, p - paper]:" << std::endl;
            std::getline(std::cin, choice);
            if (std::cin.eof())
            {
                Cleanup();
                return 1;
            }
        }

        client.Send(choice);
        std::cout << "Waiting for the other player..." << std::endl;

        // Ждем результат от сервера
        std::string result = client.Receive();
        if (result == "win")
        {
            std::cout << "You win!" << std::endl;
        }
        else if (result == "lose")
        {
            std::cout << "You lose!" << std::endl;
        }
        else if (result == "draw")
        {
            std::cout << "Draw!" << std::endl;
        }
        else
        {
            std::cout << "Connection to server lost" << std::endl;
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