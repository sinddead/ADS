// Copyright 2024 Marina Usova

#include <stdexcept>
#include "../lib_algorithms/algorithms.h"
#include "../lib_stack_on_mass/stack_on_mass.h"

float division(int a, int b) {
    if (b == 0) {
        throw std::invalid_argument("Input Error: can't divide by zero!");
    }
    return static_cast<float>(a) / b;
}

bool check_brackets(std::string expressions) {
    StackOnMass<char> stack(100);
    bool flag = true;
    char tmp = 1;
    for (size_t i = 0; i < expressions.size(); i++) {
        if (i == 0) {
            stack.push(expressions[i]);
        }
        else {
            if (stack.show_last() == '(' || stack.show_last() == '{' || stack.show_last() == '[') {
                if (expressions[i] == ')' || expressions[i] == '}' || expressions[i] == ']') {
                    tmp = stack.pop();
                    if (tmp == '(' && expressions[i] == ')') continue;
                    if (tmp == '{' && expressions[i] == '}') continue;
                    if (tmp == '[' && expressions[i] == ']') continue;
                    flag = false;
                }
                stack.push(expressions[i]);
            }
            else flag = false;
        }
    }
    if (!stack.is_empty()) flag = false;
    return flag;
}
