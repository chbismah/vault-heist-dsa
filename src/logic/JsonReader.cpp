#include "JsonReader.h"

JsonReader::JsonReader()
{
    text = "";
    position = 0;
    failed = false;
}

void JsonReader::setText(const string& newText)
{
    text = newText;
    position = 0;
    failed = false;
    if (text.size() >= 3 && (unsigned char)text[0] == 0xEF && (unsigned char)text[1] == 0xBB && (unsigned char)text[2] == 0xBF)
    {
        position = 3;
    }
}

void JsonReader::skipSpaces()
{
    while (position < (int)text.size())
    {
        char c = text[position];
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        {
            position++;
        }
        else
        {
            break;
        }
    }
}

char JsonReader::peek()
{
    skipSpaces();
    if (position >= (int)text.size())
    {
        return '\0';
    }
    return text[position];
}

bool JsonReader::accept(char expected)
{
    if (peek() == expected)
    {
        position++;
        return true;
    }
    return false;
}

bool JsonReader::expect(char expected)
{
    if (accept(expected))
    {
        return true;
    }
    failed = true;
    return false;
}

bool JsonReader::readString(string& result)
{
    result = "";
    if (!expect('"'))
    {
        return false;
    }
    while (position < (int)text.size())
    {
        char c = text[position];
        position++;
        if (c == '"')
        {
            return true;
        }
        if (c == '\\')
        {
            if (position >= (int)text.size())
            {
                break;
            }
            char next = text[position];
            position++;
            if (next == 'n')
            {
                result += '\n';
            }
            else if (next == 't')
            {
                result += '\t';
            }
            else if (next == 'r')
            {
                result += '\r';
            }
            else if (next == 'u')
            {
                position += 4;
                result += '?';
            }
            else
            {
                result += next;
            }
        }
        else
        {
            result += c;
        }
    }
    failed = true;
    return false;
}

bool JsonReader::readNumber(string& result)
{
    result = "";
    skipSpaces();
    while (position < (int)text.size())
    {
        char c = text[position];
        if ((c >= '0' && c <= '9') || c == '-' || c == '+' || c == '.' || c == 'e' || c == 'E')
        {
            result += c;
            position++;
        }
        else
        {
            break;
        }
    }
    if (result == "")
    {
        failed = true;
        return false;
    }
    return true;
}

bool JsonReader::readValueAsText(string& result)
{
    char c = peek();
    if (c == '"')
    {
        return readString(result);
    }
    if (c == 't' && text.compare(position, 4, "true") == 0)
    {
        position += 4;
        result = "1";
        return true;
    }
    if (c == 'f' && text.compare(position, 5, "false") == 0)
    {
        position += 5;
        result = "0";
        return true;
    }
    return readNumber(result);
}

bool JsonReader::skipValue()
{
    char c = peek();
    string ignored;
    if (c == '{' || c == '[')
    {
        char close = '}';
        if (c == '[')
        {
            close = ']';
        }
        position++;
        if (accept(close))
        {
            return true;
        }
        while (!failed)
        {
            if (close == '}')
            {
                readString(ignored);
                expect(':');
            }
            skipValue();
            if (accept(','))
            {
                continue;
            }
            return expect(close);
        }
        return false;
    }
    return readValueAsText(ignored);
}

bool JsonReader::hasFailed() const
{
    return failed;
}

bool JsonReader::atEnd()
{
    return peek() == '\0';
}
