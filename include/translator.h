#pragma once

#include <iostream>
#include <string>
#include "vector.h"
#include "stack.h"

enum TokenType {
	NUMBER,
	OPERATOR,
	LEFT,
	RIGHT,
	END,

};

struct Token {
	TokenType type;
	std::string str;
	double num;

	Token() : type(END), str(""), num(0.0) {}
	Token(TokenType b, const std::string& a = "") : type(b), str(a),num(0.0){
		if (b == NUMBER) {
            num = 0.0;
			bool isNeg = false;
			bool wasDot = false;
			double step = 0.1;
			size_t i = 0;

			if (a[i] == '-') {
				isNeg = true;
				i = 1;
			}

			for (; i < a.length(); i++) {
				char ch = a[i];
				if (ch == '.') {
					wasDot = true;
					continue;
				}

				if (ch >= '0' && ch <= '9') {
					if (!wasDot) {
						num = num * 10.0 + (ch - '0');
					}
					else {
						num += (ch - '0') * step;
						step *= 0.1;
					}
				}
			}
			if (isNeg) {
				num = -num;
			}
		}
	}

};

class Translator {
private:
	std::string str;
	size_t pos;
	Token curToken;

	bool isSpace(char c) {
		return c == ' ';
	}

	bool isNum(char c) {
		return c >= '0' && c <= '9';
	}

	bool isOperator(char c) {
		return c == '+' || c == '-' || c == '*' || c == '/';
	}

	int priority(char c) {
		if (c == '+' || c == '-') return 1;
		if (c == '*' || c == '/') return 2;
		return 0;
	}

	enum LexState { LXSTART, LXNUMBER, LXDONE, LXERROR };
	LexState state;

	void LexAnalyser() {         // Lexicheskiy analis
        state = LXSTART;
		std::string tokenValue;
		bool wasDot = false;
		bool isNeg = false;
        bool afterDot = false;

		while (pos < str.length() && isSpace(str[pos])) {
			pos++;
		}

        while (state != LXDONE && state != LXERROR && pos <= str.length()) {

            char c = (pos < str.length()) ? str[pos] : '\0';

            switch (state) {
            case LXSTART:
                if (c == '\0') {
                    curToken = Token(END, "");
                    state = LXDONE;
                }
                else if (isNum(c)) {
                    tokenValue += c;
                    pos++;
                    afterDot = true;
                    state = LXNUMBER;
                }
                else if (c == '.' || (c == '-' && (pos == 0 || str[pos - 1] == '(' || isOperator(str[pos - 1])))) {
                    if (c == '.' && pos > 0 && isOperator(str[pos - 1])) {
                        state = LXERROR;
                        throw "Oshibka";
                    }
                    if (c == '-') {
                        isNeg = true;
                        tokenValue += c;
                        pos++;
                        c = (pos < str.length()) ? str[pos] : '\0';
                    }
                    if (c == '.') {
                        state = LXERROR;
                        throw "Oshibka";
                    }
                    state = LXNUMBER;
                }
                else if (isOperator(c)) {
                    tokenValue = c;
                    pos++;
                    curToken = Token(OPERATOR, tokenValue);
                    state = LXDONE;
                }
                else if (c == '(') {
                    tokenValue = c;
                    pos++;
                    curToken = Token(LEFT, tokenValue);
                    state = LXDONE;
                }
                else if (c == ')') {
                    tokenValue = c;
                    pos++;
                    curToken = Token(RIGHT, tokenValue);
                    state = LXDONE;
                }
                else {
                    state = LXERROR;
                    throw "Oshibka";
                }
                break;

            case LXNUMBER:
                if (isNum(c)) {
                    tokenValue += c;
                    pos++;
                    afterDot = true;
                }
                else if (c == '.' && !wasDot) {
                    tokenValue += c;
                    pos++;
                    wasDot = true;
                }
                else {
                    if (!afterDot) {
                        state = LXERROR;
                        throw "Oshibka";
                    }
                    if (wasDot && tokenValue.back() == '.') {
                        state = LXERROR;
                        throw "Oshibka";
                    }
                    curToken = Token(NUMBER, tokenValue);
                    state = LXDONE;
                }
                break;

            case LXDONE:
                break;

            case LXERROR:
                throw "Oshibka";
                break;
            }
        }

        if (state == LXERROR) {
            throw "Oshibka";
        }
	}

    enum SyntState {STOPERAND, STOPERATOR, STDONE, STERROR};

    Vector<Token>SyntAnalyser() {       // Sintaksicheskiy analis i perevod v polskuu formu
        Vector<Token> PRN;
        Stack<Token> operators;
        SyntState state = STOPERAND;
        while (state != STDONE && state != STERROR) {
            switch (state) {
            case STOPERAND:
                if (curToken.type == NUMBER) {
                    PRN.push_back(curToken);
                    state = STOPERATOR;
                    LexAnalyser();
                }
                else if (curToken.type == LEFT) {
                    operators.push(curToken);
                    state = STOPERAND;
                    LexAnalyser();
                }
                else if (curToken.type == END) {
                    state = STERROR;
                    throw "Oshibka";
                }
                else {
                    state = STERROR;
                    throw "Oshibka";
                }
                break;
            case STOPERATOR:
                if (curToken.type == OPERATOR) {
                    char currentOper = curToken.str[0];

                    while (!operators.empty() && operators.top().type == OPERATOR) {
                        char topOper = operators.top().str[0];
                        if (priority(topOper) >= priority(currentOper)) {
                            PRN.push_back(operators.top());
                            operators.pop();
                        }
                        else {
                            break;
                        }
                    }

                    operators.push(curToken);
                    state = STOPERAND;
                    LexAnalyser();
                }
                else if (curToken.type == RIGHT) {
                    bool foundLeftParen = false;
                    while (!operators.empty()) {
                        Token top = operators.top();
                        operators.pop();

                        if (top.type == LEFT) {
                            foundLeftParen = true;
                            break;
                        }
                        else {
                            PRN.push_back(top);
                        }
                    }

                    if (!foundLeftParen) {
                        state = STERROR;
                        throw "Oshibka";
                    }
                    state = STOPERATOR;
                    LexAnalyser();
                }
                else if (curToken.type == END) {
                    while (!operators.empty()) {
                        Token top = operators.top();
                        operators.pop();

                        if (top.type == LEFT) {
                            state = STERROR;
                            throw "Oshibka";
                        }
                        PRN.push_back(top);
                    }
                    state = STDONE;
                }
                else {
                    state = STERROR;
                    throw "Oshibka";
                }
                break;

            case STDONE:
                break;

            case STERROR:
                throw "Oshibka";
                break;
            }
        }

        return PRN;
    }

    double calculateRPN(const Vector<Token>& RPN) {   //Vichislenie poskoy formi
        Stack<double> stk;

        for (size_t i = 0; i < RPN.sizev(); i++) {
            const Token& token = RPN[i];

            if (token.type == NUMBER) {
                stk.push(token.num);
            }
            else if (token.type == OPERATOR) {
                if (stk.size() < 2) {
                    throw "Oshibka";
                }

                double operand2 = stk.top();
                stk.pop();
                double operand1 = stk.top();
                stk.pop();

                double result;
                char op = token.str[0];
                switch (op) {
                case '+': result = operand1 + operand2; break;
                case '-': result = operand1 - operand2; break;
                case '*': result = operand1 * operand2; break;
                case '/':
                    if (operand2 == 0.0) throw "Oshibka";
                    result = operand1 / operand2;
                    break;
                default: throw "Oshibka";
                }

                stk.push(result);
            }
        }

        if (stk.size() != 1) {
            throw "Oshibka";
        }

        return stk.top();
    }

    public:
        Translator() : pos(0), state(LXSTART) {}

        double calculate(const std::string& source) {
            str = source;
            pos = 0;
            state = LXSTART;

            LexAnalyser();
            Vector<Token> rpn = SyntAnalyser();
            return calculateRPN(rpn);
        }
};

