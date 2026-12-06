// Сервер игры "Камень-ножницы-бумага" на двух игроков:
// - ждет подключения двух игроков
// - получает от каждого жест: r - камень, s - ножницы, p - бумага
// - определяет победителя и отправляет каждому игроку результат: win / lose / draw

#include <tcp_socket.hpp>

#include <iostream>
#include <string>
#include <exception>

// Возвращает true, если жест a побеждает жест b
bool Beats(char a, char b)
{
    return (a == 'r' && b == 's') || (a == 's' && b == 'p') || (a == 'p' && b == 'r');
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
        server.Listen(2);

        std::cout << "Started listening connections on " << address << ":" << port << std::endl;

        // Принимаем двух игроков последовательно
        TcpSocket player1 = server.Accept();
        std::cout << "Player 1 connected" << std::endl;
        TcpSocket player2 = server.Accept();
        std::cout << "Player 2 connected" << std::endl;

        // Ждем жесты обоих игроков
        std::string choice1 = player1.Receive();
        std::string choice2 = player2.Receive();
        if (choice1.empty() || choice2.empty())
        {
            std::cerr << "A player disconnected before making a choice" << std::endl;
            Cleanup();
            return 1;
        }

        char a = choice1[0];
        char b = choice2[0];
        std::cout << "Player 1: " << a << ", Player 2: " << b << std::endl;

        // Определяем результат и отправляем его обоим игрокам
        if (a == b)
        {
            player1.Send("draw");
            player2.Send("draw");
        }
        else if (Beats(a, b))
        {
            player1.Send("win");
            player2.Send("lose");
        }
        else
        {
            player1.Send("lose");
            player2.Send("win");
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