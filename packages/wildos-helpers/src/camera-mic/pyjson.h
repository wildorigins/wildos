// JSON that reads and writes exactly as Python's json module does with
// sort_keys=True: the same spacing, the same \u escapes for anything outside
// printable ASCII, floats in Python's shortest repr ("1764412345.5", "2.0",
// "1e-05") and integers kept apart from floats. The state file, the memory
// file and the journal lines were written by the Python version first, so
// Settings, the taskbar and a service upgraded mid-session see no change.
// QJsonValue cannot do this: it turns 2.0 into 2.

#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace pyjson {

struct Value;
using Array = std::vector<Value>;
// Ordered by UTF-8 bytes, which is code point order, as sorted() is.
using Object = std::map<std::string, Value>;

struct Value {
    std::variant<std::nullptr_t, bool, std::int64_t, double, std::string, Array, Object> v;

    Value() : v(nullptr) {}
    Value(std::nullptr_t) : v(nullptr) {}
    Value(bool b) : v(b) {}
    Value(int i) : v(std::int64_t(i)) {}
    Value(std::int64_t i) : v(i) {}
    Value(double d) : v(d) {}
    Value(const char *s) : v(std::string(s)) {}
    Value(std::string s) : v(std::move(s)) {}
    Value(Array a) : v(std::move(a)) {}
    Value(Object o) : v(std::move(o)) {}

    bool isNull() const { return std::holds_alternative<std::nullptr_t>(v); }
    const bool *boolean() const { return std::get_if<bool>(&v); }
    const std::int64_t *integer() const { return std::get_if<std::int64_t>(&v); }
    const double *real() const { return std::get_if<double>(&v); }
    const std::string *str() const { return std::get_if<std::string>(&v); }
    const Array *arr() const { return std::get_if<Array>(&v); }
    const Object *obj() const { return std::get_if<Object>(&v); }
};

// json.dumps(value, sort_keys=True)
std::string dumps(const Value &value);

// json.loads of a whole document. The bytes must be valid UTF-8, as a
// file opened with encoding="utf-8" demands.
bool loads(std::string_view text, Value &out);

// JSONDecoder.raw_decode: one value at the very start of text, and where
// it ended.
bool rawDecode(std::string_view text, Value &out, std::size_t &end);

bool validUtf8(std::string_view text);

// repr(float) and round(float, 3).
std::string floatRepr(double d);
double round3(double d);

// The Python operations the helper relies on.
bool truthy(const Value &v);
bool equal(const Value &a, const Value &b);
// str(v) for the scalars props hold.
std::string str(const Value &v);
// int(v); nothing where Python raises.
std::optional<std::int64_t> toInt(const Value &v);
// The key v finds in a dict whose keys are integers (1.0 and True find 1).
std::optional<std::int64_t> intKey(const Value &v);

const Value *get(const Object &o, const std::string &key);
const Value *get(const Value &o, const std::string &key);

} // namespace pyjson
