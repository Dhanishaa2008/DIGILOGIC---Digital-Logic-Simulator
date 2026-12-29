#ifndef LOGICGATE_H
#define LOGICGATE_H

#include <QString>

class LogicGate {
public:
    enum class Type { AND, OR, NOT, NAND, NOR, XOR, XNOR };

    static bool evaluate(Type type, bool a, bool b = false);
    static QString name(Type type);
    static QString symbol(Type type);
};

#endif
