#pragma once

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <iostream>
#include <cstdint>

enum class ValueType {
    NIL,
    BOOL,
    INT,
    FLOAT,
    STRING,
    LIST,
    OBJECT,
    FUNCTION
};

class Value {
public:
    ValueType type;
    union {
        bool boolVal;
        int64_t intVal;
        double floatVal;
    };
    std::string strVal;
    std::shared_ptr<std::vector<Value>> listVal;
    std::shared_ptr<std::unordered_map<std::string, Value>> objVal;

    inline Value() : type(ValueType::NIL), intVal(0) {}
    inline Value(bool b) : type(ValueType::BOOL), boolVal(b) {}
    inline Value(int64_t i) : type(ValueType::INT), intVal(i) {}
    inline Value(int i) : type(ValueType::INT), intVal(static_cast<int64_t>(i)) {}
    inline Value(double f) : type(ValueType::FLOAT), floatVal(f) {}
    Value(std::string s);
    Value(const char* s);
    Value(ValueType t, std::string s);
    Value(std::vector<Value> list);
    Value(std::unordered_map<std::string, Value> obj);

    inline Value(const Value& other) : type(other.type), intVal(other.intVal) {
        if (type >= ValueType::STRING) {
            if (type == ValueType::STRING || type == ValueType::FUNCTION) strVal = other.strVal;
            else if (type == ValueType::LIST) listVal = other.listVal;
            else if (type == ValueType::OBJECT) objVal = other.objVal;
        }
    }
    inline Value(Value&& other) noexcept : type(other.type), intVal(other.intVal) {
        if (type >= ValueType::STRING) {
            if (type == ValueType::STRING || type == ValueType::FUNCTION) strVal = std::move(other.strVal);
            else if (type == ValueType::LIST) listVal = std::move(other.listVal);
            else if (type == ValueType::OBJECT) objVal = std::move(other.objVal);
        }
    }
    inline Value& operator=(const Value& other) {
        if (this == &other) return *this;
        ValueType prevType = type;
        type = other.type;
        intVal = other.intVal;
        if (prevType >= ValueType::STRING || type >= ValueType::STRING) {
            if (type == ValueType::STRING || type == ValueType::FUNCTION) {
                strVal = other.strVal;
                if (prevType == ValueType::LIST) listVal.reset();
                else if (prevType == ValueType::OBJECT) objVal.reset();
            } else if (type == ValueType::LIST) {
                listVal = other.listVal;
                if (prevType == ValueType::STRING || prevType == ValueType::FUNCTION) strVal.clear();
                else if (prevType == ValueType::OBJECT) objVal.reset();
            } else if (type == ValueType::OBJECT) {
                objVal = other.objVal;
                if (prevType == ValueType::STRING || prevType == ValueType::FUNCTION) strVal.clear();
                else if (prevType == ValueType::LIST) listVal.reset();
            } else {
                if (prevType == ValueType::STRING || prevType == ValueType::FUNCTION) strVal.clear();
                else if (prevType == ValueType::LIST) listVal.reset();
                else if (prevType == ValueType::OBJECT) objVal.reset();
            }
        }
        return *this;
    }
    inline Value& operator=(Value&& other) noexcept {
        if (this == &other) return *this;
        ValueType prevType = type;
        type = other.type;
        intVal = other.intVal;
        if (prevType >= ValueType::STRING || type >= ValueType::STRING) {
            if (type == ValueType::STRING || type == ValueType::FUNCTION) {
                strVal = std::move(other.strVal);
                if (prevType == ValueType::LIST) listVal.reset();
                else if (prevType == ValueType::OBJECT) objVal.reset();
            } else if (type == ValueType::LIST) {
                listVal = std::move(other.listVal);
                if (prevType == ValueType::STRING || prevType == ValueType::FUNCTION) strVal.clear();
                else if (prevType == ValueType::OBJECT) objVal.reset();
            } else if (type == ValueType::OBJECT) {
                objVal = std::move(other.objVal);
                if (prevType == ValueType::STRING || prevType == ValueType::FUNCTION) strVal.clear();
                else if (prevType == ValueType::LIST) listVal.reset();
            } else {
                if (prevType == ValueType::STRING || prevType == ValueType::FUNCTION) strVal.clear();
                else if (prevType == ValueType::LIST) listVal.reset();
                else if (prevType == ValueType::OBJECT) objVal.reset();
            }
        }
        return *this;
    }

    explicit operator int64_t() const { return asInt(); }
    explicit operator double() const { return asFloat(); }
    explicit operator bool() const { return isTruthy(); }

    static Value makeList();
    static Value makeObject();

    bool isNil() const;
    bool isBool() const;
    bool isInt() const;
    bool isFloat() const;
    bool isNumber() const;
    bool isString() const;
    bool isList() const;
    bool isObject() const;
    bool isFunction() const;

    bool isTruthy() const;
    double asFloat() const;
    int64_t asInt() const;
    std::string toString(int depth = 0) const;
    std::string getTypeName() const;

    bool equals(const Value& other, int depth = 0) const;
    bool operator==(const Value& other) const;
    bool operator!=(const Value& other) const;
    Value operator-() const;
    Value operator+(const Value& other) const;
    Value operator-(const Value& other) const;
    Value operator*(const Value& other) const;
    Value operator/(const Value& other) const;
    Value operator%(const Value& other) const;
    Value power(const Value& other) const;
    bool operator<(const Value& other) const;
    bool operator>(const Value& other) const;
    bool operator<=(const Value& other) const;
    bool operator>=(const Value& other) const;

    Value getIndex(const Value& index) const;
    void setIndex(const Value& index, const Value& val);
    Value slice(const Value& start, const Value& end, const Value& step) const;
    bool contains(const Value& item) const;
    Value getProperty(const std::string& key) const;
    void setProperty(const std::string& key, const Value& val);
};

inline Value operator+(const Value& a, int64_t b) { return a + Value(b); }
inline Value operator+(int64_t a, const Value& b) { return Value(a) + b; }
inline Value operator+(const Value& a, int b) { return a + Value(static_cast<int64_t>(b)); }
inline Value operator+(int a, const Value& b) { return Value(static_cast<int64_t>(a)) + b; }
inline Value operator+(const Value& a, double b) { return a + Value(b); }
inline Value operator+(double a, const Value& b) { return Value(a) + b; }
inline Value operator+(const Value& a, const std::string& b) { return a + Value(b); }
inline Value operator+(const std::string& a, const Value& b) { return Value(a) + b; }
inline Value operator+(const Value& a, const char* b) { return a + Value(b); }
inline Value operator+(const char* a, const Value& b) { return Value(a) + b; }

inline Value operator-(const Value& a, int64_t b) { return a - Value(b); }
inline Value operator-(int64_t a, const Value& b) { return Value(a) - b; }
inline Value operator*(const Value& a, int64_t b) { return a * Value(b); }
inline Value operator*(int64_t a, const Value& b) { return Value(a) * b; }
inline Value operator/(const Value& a, int64_t b) { return a / Value(b); }
inline Value operator/(int64_t a, const Value& b) { return Value(a) / b; }
inline Value operator%(const Value& a, int64_t b) { return a % Value(b); }
inline Value operator%(int64_t a, const Value& b) { return Value(a) % b; }

inline bool operator==(const Value& a, int64_t b) { return a == Value(b); }
inline bool operator==(int64_t a, const Value& b) { return Value(a) == b; }
inline bool operator!=(const Value& a, int64_t b) { return a != Value(b); }
inline bool operator!=(int64_t a, const Value& b) { return Value(a) != b; }
inline bool operator<(const Value& a, int64_t b) { return a < Value(b); }
inline bool operator<(int64_t a, const Value& b) { return Value(a) < b; }
inline bool operator<=(const Value& a, int64_t b) { return a <= Value(b); }
inline bool operator<=(int64_t a, const Value& b) { return Value(a) <= b; }
inline bool operator>(const Value& a, int64_t b) { return a > Value(b); }
inline bool operator>(int64_t a, const Value& b) { return Value(a) > b; }
inline bool operator>=(const Value& a, int64_t b) { return a >= Value(b); }
inline bool operator>=(int64_t a, const Value& b) { return Value(a) >= b; }

std::ostream& operator<<(std::ostream& os, const Value& val);
