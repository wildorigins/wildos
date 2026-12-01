#include "pyjson.h"

#include <charconv>
#include <cmath>
#include <cstring>
#include <limits>

namespace pyjson {

namespace {

void appendUtf8(std::string &out, std::uint32_t c)
{
    // A lone surrogate from a \ud800 escape is kept as its three bytes, as
    // Python keeps it in the string, so dumps writes the same escape back.
    if (c < 0x80) {
        out += char(c);
    } else if (c < 0x800) {
        out += char(0xc0 | (c >> 6));
        out += char(0x80 | (c & 0x3f));
    } else if (c < 0x10000) {
        out += char(0xe0 | (c >> 12));
        out += char(0x80 | ((c >> 6) & 0x3f));
        out += char(0x80 | (c & 0x3f));
    } else {
        out += char(0xf0 | (c >> 18));
        out += char(0x80 | ((c >> 12) & 0x3f));
        out += char(0x80 | ((c >> 6) & 0x3f));
        out += char(0x80 | (c & 0x3f));
    }
}

// The next code point of s at i, surrogates included; U+FFFD for a byte
// that starts nothing.
std::uint32_t nextCodePoint(std::string_view s, std::size_t &i)
{
    const auto b = static_cast<unsigned char>(s[i]);
    int len = 0;
    std::uint32_t c = 0;
    if (b < 0x80) {
        ++i;
        return b;
    } else if ((b & 0xe0) == 0xc0) {
        len = 2;
        c = b & 0x1f;
    } else if ((b & 0xf0) == 0xe0) {
        len = 3;
        c = b & 0x0f;
    } else if ((b & 0xf8) == 0xf0) {
        len = 4;
        c = b & 0x07;
    } else {
        ++i;
        return 0xfffd;
    }
    if (i + len > s.size()) {
        ++i;
        return 0xfffd;
    }
    for (int k = 1; k < len; ++k) {
        const auto n = static_cast<unsigned char>(s[i + k]);
        if ((n & 0xc0) != 0x80) {
            ++i;
            return 0xfffd;
        }
        c = (c << 6) | (n & 0x3f);
    }
    i += len;
    return c;
}

const char HEX[] = "0123456789abcdef";

void escapeString(std::string &out, std::string_view s)
{
    out += '"';
    for (std::size_t i = 0; i < s.size();) {
        const std::uint32_t c = nextCodePoint(s, i);
        switch (c) {
        case '"': out += "\\\""; continue;
        case '\\': out += "\\\\"; continue;
        case '\n': out += "\\n"; continue;
        case '\r': out += "\\r"; continue;
        case '\t': out += "\\t"; continue;
        case '\b': out += "\\b"; continue;
        case '\f': out += "\\f"; continue;
        default: break;
        }
        if (c >= 0x20 && c <= 0x7e) {
            out += char(c);
            continue;
        }
        auto u = [&out](std::uint32_t unit) {
            out += "\\u";
            out += HEX[(unit >> 12) & 0xf];
            out += HEX[(unit >> 8) & 0xf];
            out += HEX[(unit >> 4) & 0xf];
            out += HEX[unit & 0xf];
        };
        if (c < 0x10000) {
            u(c);
        } else {
            const std::uint32_t v = c - 0x10000;
            u(0xd800 | (v >> 10));
            u(0xdc00 | (v & 0x3ff));
        }
    }
    out += '"';
}

void dump(std::string &out, const Value &value)
{
    if (value.isNull()) {
        out += "null";
    } else if (auto b = value.boolean()) {
        out += *b ? "true" : "false";
    } else if (auto i = value.integer()) {
        out += std::to_string(*i);
    } else if (auto d = value.real()) {
        if (std::isnan(*d))
            out += "NaN";
        else if (std::isinf(*d))
            out += *d > 0 ? "Infinity" : "-Infinity";
        else
            out += floatRepr(*d);
    } else if (auto s = value.str()) {
        escapeString(out, *s);
    } else if (auto a = value.arr()) {
        out += '[';
        bool first = true;
        for (const Value &item : *a) {
            if (!first)
                out += ", ";
            first = false;
            dump(out, item);
        }
        out += ']';
    } else if (auto o = value.obj()) {
        out += '{';
        bool first = true;
        for (const auto &[key, item] : *o) {
            if (!first)
                out += ", ";
            first = false;
            escapeString(out, key);
            out += ": ";
            dump(out, item);
        }
        out += '}';
    }
}

struct Parser {
    std::string_view s;
    std::size_t i = 0;

    void ws()
    {
        while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r'))
            ++i;
    }

    bool literal(const char *word)
    {
        const std::size_t n = std::strlen(word);
        if (s.substr(i, n) != word)
            return false;
        i += n;
        return true;
    }

    bool hex4(std::uint32_t &out)
    {
        if (i + 4 > s.size())
            return false;
        out = 0;
        for (int k = 0; k < 4; ++k) {
            const char c = s[i + k];
            out <<= 4;
            if (c >= '0' && c <= '9')
                out |= c - '0';
            else if (c >= 'a' && c <= 'f')
                out |= c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                out |= c - 'A' + 10;
            else
                return false;
        }
        i += 4;
        return true;
    }

    bool string(std::string &out)
    {
        ++i;
        while (true) {
            if (i >= s.size())
                return false;
            const auto c = static_cast<unsigned char>(s[i]);
            if (c == '"') {
                ++i;
                return true;
            }
            if (c < 0x20)
                return false;
            if (c != '\\') {
                out += char(c);
                ++i;
                continue;
            }
            if (++i >= s.size())
                return false;
            const char e = s[i++];
            switch (e) {
            case '"': out += '"'; break;
            case '\\': out += '\\'; break;
            case '/': out += '/'; break;
            case 'b': out += '\b'; break;
            case 'f': out += '\f'; break;
            case 'n': out += '\n'; break;
            case 'r': out += '\r'; break;
            case 't': out += '\t'; break;
            case 'u': {
                std::uint32_t c1;
                if (!hex4(c1))
                    return false;
                if (c1 >= 0xd800 && c1 <= 0xdbff && s.substr(i, 2) == "\\u") {
                    const std::size_t at = i;
                    i += 2;
                    std::uint32_t c2;
                    if (hex4(c2) && c2 >= 0xdc00 && c2 <= 0xdfff) {
                        c1 = 0x10000 + ((c1 - 0xd800) << 10) + (c2 - 0xdc00);
                    } else {
                        i = at;
                    }
                }
                appendUtf8(out, c1);
                break;
            }
            default:
                return false;
            }
        }
    }

    static bool digit(char c) { return c >= '0' && c <= '9'; }

    bool number(Value &out)
    {
        const std::size_t start = i;
        if (i < s.size() && s[i] == '-')
            ++i;
        if (i >= s.size() || !digit(s[i]))
            return false;
        if (s[i] == '0') {
            ++i;
        } else {
            while (i < s.size() && digit(s[i]))
                ++i;
        }
        bool isFloat = false;
        if (i + 1 < s.size() && s[i] == '.' && digit(s[i + 1])) {
            isFloat = true;
            i += 2;
            while (i < s.size() && digit(s[i]))
                ++i;
        }
        if (i < s.size() && (s[i] == 'e' || s[i] == 'E')) {
            std::size_t j = i + 1;
            if (j < s.size() && (s[j] == '+' || s[j] == '-'))
                ++j;
            if (j < s.size() && digit(s[j])) {
                isFloat = true;
                while (j < s.size() && digit(s[j]))
                    ++j;
                i = j;
            }
        }
        const char *first = s.data() + start;
        const char *last = s.data() + i;
        if (!isFloat) {
            std::int64_t n;
            auto r = std::from_chars(first, last, n);
            if (r.ec == std::errc() && r.ptr == last) {
                out = Value(n);
                return true;
            }
        }
        double d;
        auto r = std::from_chars(first, last, d);
        if (r.ec == std::errc::result_out_of_range)
            d = (*first == '-' ? -1 : 1) * std::numeric_limits<double>::infinity();
        else if (r.ec != std::errc())
            return false;
        out = Value(d);
        return true;
    }

    bool value(Value &out, int depth = 0)
    {
        if (i >= s.size() || depth > 1000)
            return false;
        const char c = s[i];
        if (c == '"') {
            std::string str;
            if (!string(str))
                return false;
            out = Value(std::move(str));
            return true;
        }
        if (c == '{') {
            ++i;
            Object o;
            ws();
            if (i < s.size() && s[i] == '}') {
                ++i;
                out = Value(std::move(o));
                return true;
            }
            while (true) {
                if (i >= s.size() || s[i] != '"')
                    return false;
                std::string key;
                if (!string(key))
                    return false;
                ws();
                if (i >= s.size() || s[i] != ':')
                    return false;
                ++i;
                ws();
                Value item;
                if (!value(item, depth + 1))
                    return false;
                o.insert_or_assign(std::move(key), std::move(item));
                ws();
                if (i >= s.size())
                    return false;
                if (s[i] == '}') {
                    ++i;
                    out = Value(std::move(o));
                    return true;
                }
                if (s[i] != ',')
                    return false;
                ++i;
                ws();
            }
        }
        if (c == '[') {
            ++i;
            Array a;
            ws();
            if (i < s.size() && s[i] == ']') {
                ++i;
                out = Value(std::move(a));
                return true;
            }
            while (true) {
                Value item;
                if (!value(item, depth + 1))
                    return false;
                a.push_back(std::move(item));
                ws();
                if (i >= s.size())
                    return false;
                if (s[i] == ']') {
                    ++i;
                    out = Value(std::move(a));
                    return true;
                }
                if (s[i] != ',')
                    return false;
                ++i;
                ws();
            }
        }
        if (literal("null")) {
            out = Value();
            return true;
        }
        if (literal("true")) {
            out = Value(true);
            return true;
        }
        if (literal("false")) {
            out = Value(false);
            return true;
        }
        if (literal("NaN")) {
            out = Value(std::numeric_limits<double>::quiet_NaN());
            return true;
        }
        if (literal("Infinity")) {
            out = Value(std::numeric_limits<double>::infinity());
            return true;
        }
        if (literal("-Infinity")) {
            out = Value(-std::numeric_limits<double>::infinity());
            return true;
        }
        return number(out);
    }
};

} // namespace

std::string dumps(const Value &value)
{
    std::string out;
    dump(out, value);
    return out;
}

bool validUtf8(std::string_view s)
{
    for (std::size_t i = 0; i < s.size();) {
        const auto b = static_cast<unsigned char>(s[i]);
        if (b < 0x80) {
            ++i;
            continue;
        }
        int len;
        std::uint32_t min;
        std::uint32_t c;
        if ((b & 0xe0) == 0xc0) {
            len = 2;
            min = 0x80;
            c = b & 0x1f;
        } else if ((b & 0xf0) == 0xe0) {
            len = 3;
            min = 0x800;
            c = b & 0x0f;
        } else if ((b & 0xf8) == 0xf0) {
            len = 4;
            min = 0x10000;
            c = b & 0x07;
        } else {
            return false;
        }
        if (i + len > s.size())
            return false;
        for (int k = 1; k < len; ++k) {
            const auto n = static_cast<unsigned char>(s[i + k]);
            if ((n & 0xc0) != 0x80)
                return false;
            c = (c << 6) | (n & 0x3f);
        }
        if (c < min || c > 0x10ffff || (c >= 0xd800 && c <= 0xdfff))
            return false;
        i += len;
    }
    return true;
}

bool loads(std::string_view text, Value &out)
{
    if (!validUtf8(text))
        return false;
    Parser p{text};
    p.ws();
    if (!p.value(out))
        return false;
    p.ws();
    return p.i == text.size();
}

bool rawDecode(std::string_view text, Value &out, std::size_t &end)
{
    Parser p{text};
    if (!p.value(out))
        return false;
    end = p.i;
    return true;
}

std::string floatRepr(double d)
{
    if (std::isnan(d))
        return "nan";
    if (std::isinf(d))
        return d > 0 ? "inf" : "-inf";
    char buf[64];
    auto r = std::to_chars(buf, buf + sizeof buf, d, std::chars_format::scientific);
    std::string_view sci(buf, r.ptr - buf);
    std::string out;
    if (!sci.empty() && sci[0] == '-') {
        out += '-';
        sci.remove_prefix(1);
    }
    const std::size_t e = sci.find('e');
    std::string digits;
    for (char c : sci.substr(0, e))
        if (c != '.')
            digits += c;
    int exponent = 0;
    std::from_chars(sci.data() + e + (sci[e + 1] == '+' ? 2 : 1), sci.data() + sci.size(), exponent);
    // Python writes fixed notation while the decimal point falls within
    // 16 places of the first digit and not more than 4 before it.
    const int point = exponent + 1;
    const int n = int(digits.size());
    if (point > -4 && point <= 16) {
        if (point <= 0)
            out += "0." + std::string(-point, '0') + digits;
        else if (point >= n)
            out += digits + std::string(point - n, '0') + ".0";
        else
            out += digits.substr(0, point) + "." + digits.substr(point);
    } else {
        out += digits.substr(0, 1);
        if (n > 1)
            out += "." + digits.substr(1);
        const int a = exponent < 0 ? -exponent : exponent;
        out += exponent < 0 ? "e-" : "e+";
        if (a < 10)
            out += '0';
        out += std::to_string(a);
    }
    return out;
}

double round3(double d)
{
    if (!std::isfinite(d))
        return d;
    // Correctly rounded to three places, then read back, as Python does.
    char buf[400];
    auto r = std::to_chars(buf, buf + sizeof buf, d, std::chars_format::fixed, 3);
    double out = d;
    std::from_chars(buf, r.ptr, out);
    return out;
}

bool truthy(const Value &v)
{
    if (v.isNull())
        return false;
    if (auto b = v.boolean())
        return *b;
    if (auto i = v.integer())
        return *i != 0;
    if (auto d = v.real())
        return *d != 0;
    if (auto s = v.str())
        return !s->empty();
    if (auto a = v.arr())
        return !a->empty();
    if (auto o = v.obj())
        return !o->empty();
    return false;
}

namespace {

bool numeric(const Value &v, double &d, std::int64_t &i, bool &isInt)
{
    if (auto b = v.boolean()) {
        i = *b;
        isInt = true;
        return true;
    }
    if (auto n = v.integer()) {
        i = *n;
        isInt = true;
        return true;
    }
    if (auto r = v.real()) {
        d = *r;
        isInt = false;
        return true;
    }
    return false;
}

} // namespace

bool equal(const Value &a, const Value &b)
{
    double da = 0, db = 0;
    std::int64_t ia = 0, ib = 0;
    bool inta = false, intb = false;
    const bool na = numeric(a, da, ia, inta);
    const bool nb = numeric(b, db, ib, intb);
    if (na || nb) {
        if (!na || !nb)
            return false;
        if (inta && intb)
            return ia == ib;
        return (inta ? double(ia) : da) == (intb ? double(ib) : db);
    }
    if (a.isNull() || b.isNull())
        return a.isNull() && b.isNull();
    if (auto sa = a.str()) {
        auto sb = b.str();
        return sb && *sa == *sb;
    }
    if (auto aa = a.arr()) {
        auto ab = b.arr();
        if (!ab || aa->size() != ab->size())
            return false;
        for (std::size_t k = 0; k < aa->size(); ++k)
            if (!equal((*aa)[k], (*ab)[k]))
                return false;
        return true;
    }
    if (auto oa = a.obj()) {
        auto ob = b.obj();
        if (!ob || oa->size() != ob->size())
            return false;
        for (const auto &[key, item] : *oa) {
            auto it = ob->find(key);
            if (it == ob->end() || !equal(item, it->second))
                return false;
        }
        return true;
    }
    return false;
}

std::string str(const Value &v)
{
    if (auto s = v.str())
        return *s;
    if (v.isNull())
        return "None";
    if (auto b = v.boolean())
        return *b ? "True" : "False";
    if (auto i = v.integer())
        return std::to_string(*i);
    if (auto d = v.real())
        return floatRepr(*d);
    return dumps(v);
}

std::optional<std::int64_t> toInt(const Value &v)
{
    if (auto b = v.boolean())
        return std::int64_t(*b);
    if (auto i = v.integer())
        return *i;
    if (auto d = v.real()) {
        if (!std::isfinite(*d) || std::fabs(*d) >= 9.2e18)
            return std::nullopt;
        return std::int64_t(std::trunc(*d));
    }
    auto s = v.str();
    if (!s)
        return std::nullopt;
    // int("  42 "), int("+7") and int("1_000") all work in Python.
    std::string_view t = *s;
    auto space = [](char c) { return c == ' ' || (c >= '\t' && c <= '\r') || (c >= 0x1c && c <= 0x1f); };
    while (!t.empty() && space(t.front()))
        t.remove_prefix(1);
    while (!t.empty() && space(t.back()))
        t.remove_suffix(1);
    bool negative = false;
    if (!t.empty() && (t.front() == '+' || t.front() == '-')) {
        negative = t.front() == '-';
        t.remove_prefix(1);
    }
    if (t.empty())
        return std::nullopt;
    std::string digits;
    for (std::size_t k = 0; k < t.size(); ++k) {
        const char c = t[k];
        if (c >= '0' && c <= '9') {
            digits += c;
        } else if (c == '_' && k > 0 && k + 1 < t.size() && Parser::digit(t[k - 1]) && Parser::digit(t[k + 1])) {
            continue;
        } else {
            return std::nullopt;
        }
    }
    std::int64_t n;
    auto r = std::from_chars(digits.data(), digits.data() + digits.size(), n);
    if (r.ec != std::errc())
        return std::nullopt;
    return negative ? -n : n;
}

std::optional<std::int64_t> intKey(const Value &v)
{
    if (auto b = v.boolean())
        return std::int64_t(*b);
    if (auto i = v.integer())
        return *i;
    if (auto d = v.real()) {
        if (std::isfinite(*d) && std::trunc(*d) == *d && std::fabs(*d) < 9.2e18)
            return std::int64_t(*d);
    }
    return std::nullopt;
}

const Value *get(const Object &o, const std::string &key)
{
    auto it = o.find(key);
    return it == o.end() ? nullptr : &it->second;
}

const Value *get(const Value &o, const std::string &key)
{
    auto obj = o.obj();
    return obj ? get(*obj, key) : nullptr;
}

} // namespace pyjson
