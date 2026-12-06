#pragma once

// ООП-обертка над сокетами Беркли.
// Низкоуровневые типы (socket_t, sockaddr_in, char*) остаются внутри класса.

#include <network_common.hpp>

#include <cstring>
#include <stdexcept>
#include <string>
#include <utility>

class TcpSocket
{
public:
    // RAII: сокет создается в конструкторе...
    TcpSocket()
        : sock_(socket(AF_INET, SOCK_STREAM, 0))
    {
        if (sock_ == INVALID_SOCKET)
        {
            Fail("Error creating socket");
        }
    }

    // ...и закрывается в деструкторе
    ~TcpSocket() { Close(); }

    // Сокет нельзя копировать, но можно перемещать
    TcpSocket(const TcpSocket&) = delete;
    TcpSocket& operator=(const TcpSocket&) = delete;

    TcpSocket(TcpSocket&& other) noexcept
        : sock_(std::exchange(other.sock_, INVALID_SOCKET))
    {
    }

    TcpSocket& operator=(TcpSocket&& other) noexcept
    {
        if (this != &other)
        {
            Close();
            sock_ = std::exchange(other.sock_, INVALID_SOCKET);
        }
        return *this;
    }

    // Подключение к серверу
    void Connect(const std::string& address, unsigned short port)
    {
        sockaddr_in addr = MakeAddress(address, port);
        if (connect(sock_, reinterpret_cast<sockaddr*>(&addr), sizeof(sockaddr_in)) == -1)
        {
            Fail("Error connecting to server");
        }
    }

    // Закрепление сокета за адресом
    void Bind(const std::string& address, unsigned short port)
    {
        sockaddr_in addr = MakeAddress(address, port);
        if (bind(sock_, reinterpret_cast<sockaddr*>(&addr), sizeof(sockaddr_in)) == -1)
        {
            Fail("Error binding socket");
        }
    }

    // Прослушивание сокета
    void Listen(int backlog = 1)
    {
        if (listen(sock_, backlog) == -1)
        {
            Fail("Error listening socket");
        }
    }

    // Принятие подключения, возвращает сокет подключившегося клиента
    TcpSocket Accept()
    {
        socket_t client = accept(sock_, nullptr, nullptr);
        if (client == INVALID_SOCKET)
        {
            Fail("Error accepting client");
        }
        return TcpSocket(client);
    }

    // Отправка данных
    void Send(const std::string& data)
    {
        send(sock_, data.c_str(), static_cast<netsize_t>(data.size()), 0);
    }

    // Остановка обмена данными: разблокирует recv, ожидающий в другом потоке
    // (2 - это SHUT_RDWR в Unix и SD_BOTH в Windows)
    void Shutdown()
    {
        shutdown(sock_, 2);
    }

    // Получение данных; пустая строка означает, что соединение закрыто (или ошибка)
    std::string Receive(size_t max_size = 64)
    {
        std::string data(max_size, '\0');
        ssize_t bytes = recv(sock_, &data[0], static_cast<netsize_t>(max_size), 0);
        if (bytes <= 0)
        {
            return {};
        }
        data.resize(static_cast<size_t>(bytes));
        return data;
    }

private:
    // Конструктор для уже готового дескриптора (нужен только для Accept)
    explicit TcpSocket(socket_t sock) : sock_(sock) {}

    void Close()
    {
        if (sock_ != INVALID_SOCKET)
        {
            close(sock_);
            sock_ = INVALID_SOCKET;
        }
    }

    static sockaddr_in MakeAddress(const std::string& address, unsigned short port)
    {
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        // htons - Host TO Network Short, перевод порядка байт в сетевой
        addr.sin_port = htons(port);
        inet_pton(AF_INET, address.c_str(), &addr.sin_addr);
        return addr;
    }

    [[noreturn]] static void Fail(const std::string& message)
    {
        throw std::runtime_error(message + ": " + std::strerror(errno));
    }

    socket_t sock_;
};

// Клиенту нужны только подключение, отправка и получение
class TcpClient : private TcpSocket
{
public:
    using TcpSocket::Connect;
    using TcpSocket::Send;
    using TcpSocket::Receive;
    using TcpSocket::Shutdown;
};

// Серверу нужны привязка, прослушивание и принятие подключений.
// Accept возвращает TcpSocket, через который идет обмен данными с клиентом.
class TcpServer : private TcpSocket
{
public:
    using TcpSocket::Bind;
    using TcpSocket::Listen;
    using TcpSocket::Accept;
};