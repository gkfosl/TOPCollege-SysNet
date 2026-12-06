#pragma once

// Заявка в техподдержку и ее сериализация/десериализация в поток байт.
// Формат: [длина имени][имя][длина описания][описание][приоритет][время решения]

#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <string>

struct Ticket
{
    std::string name;        // Имя заявителя
    std::string description; // Описание проблемы
    int priority = 0;        // Приоритет (1 - низкий, 2 - средний, 3 - высокий)
    double hours = 0.0;      // Время решения в часах
};

namespace detail
{
    // Дописываем в конец потока байт значение любого простого типа
    template <typename T>
    void Write(std::string& out, const T& value)
    {
        out.append(reinterpret_cast<const char*>(&value), sizeof(T));
    }

    // Читаем из потока байт значение любого простого типа, сдвигая позицию pos
    template <typename T>
    T Read(const std::string& in, size_t& pos)
    {
        if (pos + sizeof(T) > in.size())
        {
            throw std::runtime_error("Deserialization error: not enough data");
        }
        T value;
        std::memcpy(&value, in.data() + pos, sizeof(T));
        pos += sizeof(T);
        return value;
    }

    // Строка записывается как ее длина и затем символы
    inline void WriteString(std::string& out, const std::string& s)
    {
        Write(out, static_cast<std::uint32_t>(s.size()));
        out += s;
    }

    inline std::string ReadString(const std::string& in, size_t& pos)
    {
        size_t size = Read<std::uint32_t>(in, pos);
        if (pos + size > in.size())
        {
            throw std::runtime_error("Deserialization error: not enough data");
        }
        std::string s = in.substr(pos, size);
        pos += size;
        return s;
    }
}

inline std::string Serialize(const Ticket& t)
{
    std::string out;
    detail::WriteString(out, t.name);
    detail::WriteString(out, t.description);
    detail::Write(out, static_cast<std::int32_t>(t.priority));
    detail::Write(out, t.hours);
    return out;
}

inline Ticket Deserialize(const std::string& data)
{
    size_t pos = 0;
    Ticket t;
    t.name = detail::ReadString(data, pos);
    t.description = detail::ReadString(data, pos);
    t.priority = detail::Read<std::int32_t>(data, pos);
    t.hours = detail::Read<double>(data, pos);
    return t;
}