#include "logicgate.h"

bool LogicGate::evaluate(Type type, bool a, bool b) {
    switch (type) {
    case Type::AND:  return a && b;
    case Type::OR:   return a || b;
    case Type::NOT:  return !a;
    case Type::NAND: return !(a && b);
    case Type::NOR:  return !(a || b);
    case Type::XOR:  return a != b;
    case Type::XNOR: return a == b;
    }
    return false;
}

QString LogicGate::name(Type type) {
    switch (type) {
    case Type::AND: return "AND";
    case Type::OR: return "OR";
    case Type::NOT: return "NOT";
    case Type::NAND: return "NAND";
    case Type::NOR: return "NOR";
    case Type::XOR: return "XOR";
    case Type::XNOR: return "XNOR";
    }
    return "UNKNOWN";
}

QString LogicGate::symbol(Type type) {
    switch (type) {
    case Type::AND: return "A · B";
    case Type::OR: return "A + B";
    case Type::NOT: return "¬A";
    case Type::NAND: return "¬(A · B)";
    case Type::NOR: return "¬(A + B)";
    case Type::XOR: return "A ⊕ B";
    case Type::XNOR: return "¬(A ⊕ B)";
    }
    return "";
}
