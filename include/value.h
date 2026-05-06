#pragma once

#include <string>

enum class ValueType {
    INT,
    STRING
};

struct Value {
    ValueType type;
    int intValue;
    std::string stringValue;

    static Value makeInt(int value) {
        Value v;
        v.type = ValueType::INT;
        v.intValue = value;
        return v;
    }

    static Value makeString(const std::string& value) {
        Value v;
        v.type = ValueType::STRING;
        v.stringValue = value;
        return v;
    }
};
