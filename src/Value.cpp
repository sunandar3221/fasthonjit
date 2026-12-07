#include "Value.hpp"
#include <sstream>
#include <cmath>
#include <stdexcept>

Value::Value(std::string s)
    : type(ValueType::STRING), intVal(0), strVal(std::move(s)) {}

Value::Value(const char* s)
    : type(ValueType::STRING), intVal(0), strVal(s ? s : "") {}

Value::Value(ValueType t, std::string s)
    : type(t), intVal(0), strVal(std::move(s)) {}

Value::Value(std::vector<Value> list)
    : type(ValueType::LIST), intVal(0), listVal(std::make_shared<std::vector<Value>>(std::move(list))) {}

Value::Value(std::unordered_map<std::string, Value> obj)
    : type(ValueType::OBJECT), intVal(0), objVal(std::make_shared<std::unordered_map<std::string, Value>>(std::move(obj))) {}

Value Value::makeList() {
    return Value(std::vector<Value>{});
}

Value Value::makeObject() {
    return Value(std::unordered_map<std::string, Value>{});
}

bool Value::isNil() const { return type == ValueType::NIL; }
bool Value::isBool() const { return type == ValueType::BOOL; }
bool Value::isInt() const { return type == ValueType::INT; }
bool Value::isFloat() const { return type == ValueType::FLOAT; }
bool Value::isNumber() const { return type == ValueType::INT || type == ValueType::FLOAT; }
bool Value::isString() const { return type == ValueType::STRING; }
bool Value::isList() const { return type == ValueType::LIST; }
bool Value::isObject() const { return type == ValueType::OBJECT; }
bool Value::isFunction() const { return type == ValueType::FUNCTION; }

bool Value::isTruthy() const {
    switch (type) {
        case ValueType::NIL: return false;
        case ValueType::BOOL: return boolVal;
        case ValueType::INT: return intVal != 0;
        case ValueType::FLOAT: return floatVal != 0.0;
        case ValueType::STRING: return !strVal.empty();
        case ValueType::LIST: return listVal && !listVal->empty();
        case ValueType::OBJECT: return objVal && !objVal->empty();
        case ValueType::FUNCTION: return !strVal.empty();
        default: return false;
    }
}

double Value::asFloat() const {
    if (type == ValueType::FLOAT) return floatVal;
    if (type == ValueType::INT) return static_cast<double>(intVal);
    if (type == ValueType::BOOL) return boolVal ? 1.0 : 0.0;
    if (type == ValueType::STRING) {
        try { return std::stod(strVal); } catch (...) { return 0.0; }
    }
    return 0.0;
}

int64_t Value::asInt() const {
    if (type == ValueType::INT) return intVal;
    if (type == ValueType::FLOAT) return static_cast<int64_t>(floatVal);
    if (type == ValueType::BOOL) return boolVal ? 1 : 0;
    if (type == ValueType::STRING) {
        try { return std::stoll(strVal); } catch (...) { return 0; }
    }
    return 0;
}

std::string Value::toString(int depth) const {
    if (depth > 64) return "...";
    switch (type) {
        case ValueType::NIL: return "nil";
        case ValueType::BOOL: return boolVal ? "true" : "false";
        case ValueType::INT: return std::to_string(intVal);
        case ValueType::FLOAT: {
            std::ostringstream ss;
            ss << floatVal;
            return ss.str();
        }
        case ValueType::STRING: return strVal;
        case ValueType::FUNCTION: return "<function " + strVal + ">";
        case ValueType::LIST: {
            if (!listVal) return "[]";
            std::string s = "[";
            for (size_t i = 0; i < listVal->size(); ++i) {
                if (i > 0) s += ", ";
                if ((*listVal)[i].isString()) {
                    s += "\"" + (*listVal)[i].toString(depth + 1) + "\"";
                } else {
                    s += (*listVal)[i].toString(depth + 1);
                }
            }
            s += "]";
            return s;
        }
        case ValueType::OBJECT: {
            if (!objVal) return "{}";
            std::string s = "{";
            bool first = true;
            for (const auto& kv : *objVal) {
                if (!first) s += ", ";
                first = false;
                s += kv.first + ": " + kv.second.toString(depth + 1);
            }
            s += "}";
            return s;
        }
        default: return "";
    }
}

std::string Value::getTypeName() const {
    switch (type) {
        case ValueType::NIL: return "nil";
        case ValueType::BOOL: return "bool";
        case ValueType::INT: return "int";
        case ValueType::FLOAT: return "float";
        case ValueType::STRING: return "str";
        case ValueType::LIST: return "list";
        case ValueType::OBJECT: return "object";
        case ValueType::FUNCTION: return "function";
        default: return "unknown";
    }
}

bool Value::equals(const Value& other, int depth) const {
    if (depth > 64) return false;
    if (type != other.type) {
        if (isNumber() && other.isNumber()) {
            if (type == ValueType::INT && other.type == ValueType::FLOAT) {
                double d = other.floatVal;
                if (std::isnan(d) || std::isinf(d)) return false;
                if (d < -9223372036854775808.0 || d >= 9223372036854775808.0) return false;
                double trunc = std::trunc(d);
                return trunc == d && static_cast<int64_t>(trunc) == intVal;
            }
            if (type == ValueType::FLOAT && other.type == ValueType::INT) {
                return other.equals(*this, depth);
            }
            return asFloat() == other.asFloat();
        }
        return false;
    }
    switch (type) {
        case ValueType::NIL: return true;
        case ValueType::BOOL: return boolVal == other.boolVal;
        case ValueType::INT: return intVal == other.intVal;
        case ValueType::FLOAT: return floatVal == other.floatVal;
        case ValueType::STRING: return strVal == other.strVal;
        case ValueType::FUNCTION: return strVal == other.strVal;
        case ValueType::LIST: {
            if (listVal == other.listVal) return true;
            if (!listVal || !other.listVal) {
                size_t sz1 = listVal ? listVal->size() : 0;
                size_t sz2 = other.listVal ? other.listVal->size() : 0;
                return sz1 == sz2;
            }
            if (listVal->size() != other.listVal->size()) return false;
            for (size_t i = 0; i < listVal->size(); ++i) {
                if (!(*listVal)[i].equals((*other.listVal)[i], depth + 1)) return false;
            }
            return true;
        }
        case ValueType::OBJECT: {
            if (objVal == other.objVal) return true;
            if (!objVal || !other.objVal) {
                size_t sz1 = objVal ? objVal->size() : 0;
                size_t sz2 = other.objVal ? other.objVal->size() : 0;
                return sz1 == sz2;
            }
            if (objVal->size() != other.objVal->size()) return false;
            for (const auto& kv : *objVal) {
                auto it = other.objVal->find(kv.first);
                if (it == other.objVal->end() || !it->second.equals(kv.second, depth + 1)) return false;
            }
            return true;
        }
        default: return false;
    }
}

bool Value::operator==(const Value& other) const {
    return equals(other, 0);
}

Value Value::operator-() const {
    if (type == ValueType::INT) return Value(-intVal);
    if (type == ValueType::FLOAT) return Value(-floatVal);
    if (type == ValueType::BOOL) return Value(boolVal ? int64_t(-1) : int64_t(0));
    throw std::runtime_error("unary '-' requires a number");
}

bool Value::operator!=(const Value& other) const {
    return !(*this == other);
}

Value Value::operator+(const Value& other) const {
    if (type == ValueType::INT && other.type == ValueType::INT) {
        return Value(intVal + other.intVal);
    }
    if (isString() || other.isString()) {
        return Value(toString() + other.toString());
    }
    if (isList() && other.isList()) {
        std::vector<Value> merged;
        if (listVal) merged.insert(merged.end(), listVal->begin(), listVal->end());
        if (other.listVal) merged.insert(merged.end(), other.listVal->begin(), other.listVal->end());
        return Value(merged);
    }
    return Value(asFloat() + other.asFloat());
}

Value Value::operator-(const Value& other) const {
    if (type == ValueType::INT && other.type == ValueType::INT) {
        return Value(intVal - other.intVal);
    }
    return Value(asFloat() - other.asFloat());
}

Value Value::operator*(const Value& other) const {
    if (type == ValueType::INT && other.type == ValueType::INT) {
        return Value(intVal * other.intVal);
    }
    if (isString() && other.isInt()) {
        if (other.intVal <= 0 || strVal.empty()) return Value("");
        size_t count = static_cast<size_t>(other.intVal);
        if (count > SIZE_MAX / strVal.size()) throw std::runtime_error("string repetition overflow");
        std::string res;
        res.reserve(strVal.size() * count);
        for (size_t i = 0; i < count; ++i) res += strVal;
        return Value(std::move(res));
    }
    if (isInt() && other.isString()) {
        if (intVal <= 0 || other.strVal.empty()) return Value("");
        size_t count = static_cast<size_t>(intVal);
        if (count > SIZE_MAX / other.strVal.size()) throw std::runtime_error("string repetition overflow");
        std::string res;
        res.reserve(other.strVal.size() * count);
        for (size_t i = 0; i < count; ++i) res += other.strVal;
        return Value(std::move(res));
    }
    if (isList() && other.isInt()) {
        if (other.intVal <= 0 || !listVal || listVal->empty()) return Value::makeList();
        size_t count = static_cast<size_t>(other.intVal);
        if (count > SIZE_MAX / listVal->size()) throw std::runtime_error("list repetition overflow");
        std::vector<Value> res;
        res.reserve(listVal->size() * count);
        for (size_t i = 0; i < count; ++i) {
            res.insert(res.end(), listVal->begin(), listVal->end());
        }
        return Value(std::move(res));
    }
    if (isInt() && other.isList()) {
        if (intVal <= 0 || !other.listVal || other.listVal->empty()) return Value::makeList();
        size_t count = static_cast<size_t>(intVal);
        if (count > SIZE_MAX / other.listVal->size()) throw std::runtime_error("list repetition overflow");
        std::vector<Value> res;
        res.reserve(other.listVal->size() * count);
        for (size_t i = 0; i < count; ++i) {
            res.insert(res.end(), other.listVal->begin(), other.listVal->end());
        }
        return Value(std::move(res));
    }
    return Value(asFloat() * other.asFloat());
}

Value Value::operator/(const Value& other) const {
    double denom = other.asFloat();
    if (denom == 0.0) {
        throw std::runtime_error("division by zero");
    }
    if (type == ValueType::INT && other.type == ValueType::INT &&
        !(intVal == INT64_MIN && other.intVal == -1) && (intVal % other.intVal == 0)) {
        return Value(intVal / other.intVal);
    }
    return Value(asFloat() / denom);
}

Value Value::operator%(const Value& other) const {
    int64_t denom = other.asInt();
    if (denom == 0) {
        throw std::runtime_error("modulo by zero");
    }
    if (asInt() == INT64_MIN && denom == -1) return Value(static_cast<int64_t>(0));
    return Value(asInt() % denom);
}

bool Value::operator<(const Value& other) const {
    if (isNil() || other.isNil()) return false;
    if (type == ValueType::INT && other.type == ValueType::INT) {
        return intVal < other.intVal;
    }
    if (isNumber() && other.isNumber()) {
        return asFloat() < other.asFloat();
    }
    if (isString() && other.isString()) {
        return strVal < other.strVal;
    }
    return false;
}

bool Value::operator>(const Value& other) const {
    if (isNil() || other.isNil()) return false;
    return other < *this;
}

bool Value::operator<=(const Value& other) const {
    if (isNil() || other.isNil()) return false;
    return (*this < other) || (*this == other);
}

bool Value::operator>=(const Value& other) const {
    if (isNil() || other.isNil()) return false;
    return (other < *this) || (*this == other);
}

Value Value::getIndex(const Value& index) const {
    if (isList()) {
        if (!listVal) return Value();
        int64_t idx = index.asInt();
        if (idx < 0) idx += static_cast<int64_t>(listVal->size());
        if (idx >= 0 && idx < static_cast<int64_t>(listVal->size())) {
            return (*listVal)[static_cast<size_t>(idx)];
        }
        return Value();
    }
    if (isObject()) {
        if (!objVal) return Value();
        auto it = objVal->find(index.toString());
        if (it != objVal->end()) return it->second;
        return Value();
    }
    if (isString()) {
        int64_t idx = index.asInt();
        if (idx < 0) idx += static_cast<int64_t>(strVal.size());
        if (idx >= 0 && idx < static_cast<int64_t>(strVal.size())) {
            return Value(std::string(1, strVal[static_cast<size_t>(idx)]));
        }
        return Value("");
    }
    return Value();
}

void Value::setIndex(const Value& index, const Value& val) {
    if (isList()) {
        if (!listVal) listVal = std::make_shared<std::vector<Value>>();
        int64_t idx = index.asInt();
        if (idx < 0) {
            idx += static_cast<int64_t>(listVal->size());
        }
        if (idx >= 0) {
            if (idx >= static_cast<int64_t>(listVal->size())) {
                listVal->resize(static_cast<size_t>(idx + 1));
            }
            (*listVal)[static_cast<size_t>(idx)] = val;
        }
    } else if (isObject()) {
        if (!objVal) objVal = std::make_shared<std::unordered_map<std::string, Value>>();
        (*objVal)[index.toString()] = val;
    }
}

Value Value::power(const Value& other) const {
    if (type == ValueType::INT && other.type == ValueType::INT && other.intVal >= 0) {
        int64_t base = intVal;
        int64_t exp = other.intVal;
        int64_t res = 1;
        bool overflow = false;
        while (exp > 0) {
            if (exp & 1) {
                if (base != 0 && std::abs(res) > INT64_MAX / std::abs(base)) { overflow = true; break; }
                res *= base;
            }
            exp >>= 1;
            if (exp > 0) {
                if (base != 0 && std::abs(base) > INT64_MAX / std::abs(base)) { overflow = true; break; }
                base *= base;
            }
        }
        if (!overflow) return Value(res);
    }
    return Value(std::pow(asFloat(), other.asFloat()));
}

Value Value::slice(const Value& startVal, const Value& endVal, const Value& stepVal) const {
    int64_t step = stepVal.isNil() ? 1 : stepVal.asInt();
    if (step == 0) throw std::runtime_error("slice step cannot be zero");
    if (isList()) {
        if (!listVal) return Value::makeList();
        int64_t n = static_cast<int64_t>(listVal->size());
        int64_t start = startVal.isNil() ? (step > 0 ? 0 : n - 1) : startVal.asInt();
        int64_t end = endVal.isNil() ? (step > 0 ? n : -n - 1) : endVal.asInt();
        if (start < 0) start += n;
        if (end < 0) end += n;
        if (step > 0) {
            if (start < 0) start = 0;
            if (end > n) end = n;
        } else {
            if (start >= n) start = n - 1;
            if (end < -1) end = -1;
        }
        std::vector<Value> res;
        if (step > 0) {
            for (int64_t i = start; i < end; i += step) res.push_back((*listVal)[static_cast<size_t>(i)]);
        } else {
            for (int64_t i = start; i > end; i += step) res.push_back((*listVal)[static_cast<size_t>(i)]);
        }
        return Value(std::move(res));
    }
    if (isString()) {
        int64_t n = static_cast<int64_t>(strVal.size());
        int64_t start = startVal.isNil() ? (step > 0 ? 0 : n - 1) : startVal.asInt();
        int64_t end = endVal.isNil() ? (step > 0 ? n : -n - 1) : endVal.asInt();
        if (start < 0) start += n;
        if (end < 0) end += n;
        if (step > 0) {
            if (start < 0) start = 0;
            if (end > n) end = n;
        } else {
            if (start >= n) start = n - 1;
            if (end < -1) end = -1;
        }
        std::string res;
        if (step > 0) {
            for (int64_t i = start; i < end; i += step) res.push_back(strVal[static_cast<size_t>(i)]);
        } else {
            for (int64_t i = start; i > end; i += step) res.push_back(strVal[static_cast<size_t>(i)]);
        }
        return Value(std::move(res));
    }
    return Value();
}

bool Value::contains(const Value& item) const {
    if (isList()) {
        if (!listVal) return false;
        for (const auto& el : *listVal) {
            if (el == item) return true;
        }
        return false;
    }
    if (isObject()) {
        if (!objVal) return false;
        return objVal->find(item.toString()) != objVal->end();
    }
    if (isString()) {
        return strVal.find(item.toString()) != std::string::npos;
    }
    return false;
}

Value Value::getProperty(const std::string& key) const {
    if (isObject()) {
        if (!objVal) return Value();
        auto it = objVal->find(key);
        if (it != objVal->end()) return it->second;
    }
    return Value();
}

void Value::setProperty(const std::string& key, const Value& val) {
    if (!isObject()) {
        const_cast<Value*>(this)->type = ValueType::OBJECT;
        const_cast<Value*>(this)->objVal = std::make_shared<std::unordered_map<std::string, Value>>();
    }
    if (!objVal) objVal = std::make_shared<std::unordered_map<std::string, Value>>();
    (*objVal)[key] = val;
}

std::ostream& operator<<(std::ostream& os, const Value& val) {
    os << val.toString();
    return os;
}
