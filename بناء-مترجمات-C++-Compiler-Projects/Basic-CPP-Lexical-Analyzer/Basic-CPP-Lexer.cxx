#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <map>

using namespace std;

// أنواع الوحدات (Tokens)
enum class TokenType {
    KEYWORD,
    IDENTIFIER,
    NUMBER,
    OPERATOR,
    PUNCTUATION,
    STRING_LITERAL,
    CHAR_LITERAL,
    COMMENT,
    PREPROCESSOR,
    UNKNOWN
};

// بنية تمثل وحدة (Token)
struct Token {
    string value;
    TokenType type;
    size_t line;
};

// مجموعة الكلمات المفتاحية في لغة C++
const unordered_set<string> keywords = {
    "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor",
    "bool", "break", "case", "catch", "char", "char8_t", "char16_t", "char32_t",
    "class", "compl", "concept", "const", "consteval", "constexpr", "const_cast",
    "continue", "co_await", "co_return", "co_yield", "decltype", "default", "delete",
    "do", "double", "dynamic_cast", "else", "enum", "explicit", "export", "extern",
    "false", "float", "for", "friend", "goto", "if", "inline", "int", "long",
    "mutable", "namespace", "new", "noexcept", "not", "not_eq", "nullptr", "operator",
    "or", "or_eq", "private", "protected", "public", "register", "reinterpret_cast",
    "requires", "return", "short", "signed", "sizeof", "static", "static_assert",
    "static_cast", "struct", "switch", "template", "this", "thread_local", "throw",
    "true", "try", "typedef", "typeid", "typename", "union", "unsigned", "using",
    "virtual", "void", "volatile", "wchar_t", "while", "xor", "xor_eq"
};

// مجموعة العوامل في لغة C++
const unordered_set<string> operators = {
    "+", "-", "*", "/", "%", "++", "--", "==", "!=", "<", ">", "<=", ">=", "&&", 
    "||", "!", "&", "|", "^", "~", "<<", ">>", "=", "+=", "-=", "*=", "/=", "%=",
    "<<=", ">>=", "&=", "^=", "|=", "->", ".", "->*", ".*", "?:"
};

// مجموعة علامات الترقيم
const unordered_set<string> punctuations = {
    ";", ",", "(", ")", "{", "}", "[", "]", ":", "?"
};

// دالة للتحقق مما إذا كانت السلسلة رقمًا
bool isNumber(const string& str) {
    if (str.empty()) return false;
    
    size_t i = 0;
    // التحقق من الإشارة
    if (str[0] == '-' || str[0] == '+') i++;
    
    bool hasDecimal = false;
    bool hasDigits = false;
    
    for (; i < str.size(); ++i) {
        if (isdigit(str[i])) {
            hasDigits = true;
        } else if (str[i] == '.' && !hasDecimal) {
            hasDecimal = true;
        } else {
            return false;
        }
    }
    
    return hasDigits;
}

// دالة للتحقق مما إذا كانت السلسلة معرفًا صالحًا
bool isValidIdentifier(const string& str) {
    if (str.empty()) return false;
    if (isdigit(str[0])) return false;
    
    for (char c : str) {
        if (!isalnum(c) && c != '_') {
            return false;
        }
    }
    
    return true;
}

// دالة لتقسيم السطر إلى وحدات (tokens)
vector<Token> tokenize(const string& line, size_t line_num) {
    vector<Token> tokens;
    string current;
    
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        
        // التعامل مع المسافات البيضاء
        if (isspace(c)) {
            if (!current.empty()) {
                Token token;
                token.value = current;
                token.line = line_num;
                
                // تحديد نوع الوحدة
                if (keywords.find(current) != keywords.end()) {
                    token.type = TokenType::KEYWORD;
                } else if (isNumber(current)) {
                    token.type = TokenType::NUMBER;
                } else if (operators.find(current) != operators.end()) {
                    token.type = TokenType::OPERATOR;
                } else if (punctuations.find(current) != punctuations.end()) {
                    token.type = TokenType::PUNCTUATION;
                } else if (isValidIdentifier(current)) {
                    token.type = TokenType::IDENTIFIER;
                } else {
                    token.type = TokenType::UNKNOWN;
                }
                
                tokens.push_back(token);
                current.clear();
            }
            continue;
        }
        
        // التعامل مع العوامل متعددة الأحرف
        if (!current.empty() && operators.find(current + c) != operators.end()) {
            current += c;
            continue;
        } else if (!current.empty() && operators.find(current) != operators.end()) {
            Token token;
            token.value = current;
            token.type = TokenType::OPERATOR;
            token.line = line_num;
            tokens.push_back(token);
            current.clear();
        }
        
        // التعامل مع علامات الترقيم
        if (punctuations.find(string(1, c)) != punctuations.end()) {
            if (!current.empty()) {
                Token token;
                token.value = current;
                token.line = line_num;
                
                if (keywords.find(current) != keywords.end()) {
                    token.type = TokenType::KEYWORD;
                } else if (isNumber(current)) {
                    token.type = TokenType::NUMBER;
                } else if (isValidIdentifier(current)) {
                    token.type = TokenType::IDENTIFIER;
                } else {
                    token.type = TokenType::UNKNOWN;
                }
                
                tokens.push_back(token);
                current.clear();
            }
            
            Token punct;
            punct.value = string(1, c);
            punct.type = TokenType::PUNCTUATION;
            punct.line = line_num;
            tokens.push_back(punct);
            continue;
        }
        
        current += c;
    }
    
    // إضافة الوحدة الأخيرة إذا وجدت
    if (!current.empty()) {
        Token token;
        token.value = current;
        token.line = line_num;
        
        if (keywords.find(current) != keywords.end()) {
            token.type = TokenType::KEYWORD;
        } else if (isNumber(current)) {
            token.type = TokenType::NUMBER;
        } else if (operators.find(current) != operators.end()) {
            token.type = TokenType::OPERATOR;
        } else if (punctuations.find(current) != punctuations.end()) {
            token.type = TokenType::PUNCTUATION;
        } else if (isValidIdentifier(current)) {
            token.type = TokenType::IDENTIFIER;
        } else {
            token.type = TokenType::UNKNOWN;
        }
        
        tokens.push_back(token);
    }
    
    return tokens;
}

// دالة لتحويل نوع الوحدة إلى سلسلة نصية
string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::KEYWORD: return "KEYWORD  كلمة مفتاحية";
        case TokenType::IDENTIFIER: return  "IDENTIFIER  معرف";
        case TokenType::NUMBER: return "NUMBER  رقم";
        case TokenType::OPERATOR: return " OPERATOR  عامل";
        case TokenType::PUNCTUATION: return "PUNCTUATION   علامة ترقيم";
        case TokenType::STRING_LITERAL: return "STRING_LITERAL   سلسلة نصية";
        case TokenType::CHAR_LITERAL: return "CHAR_LITERAL  حرف";
        case TokenType::COMMENT: return "COMMENT  تعليق";
        case TokenType::PREPROCESSOR: return "PREPROCESSOR   توجيه معالج";
        default: return "غير معروف";
    }
}

// دالة لعرض الوحدات
void printTokens(const vector<Token>& tokens) {
    for (const Token& token : tokens) {
        cout << "[" << token.line << "] " << token.value << " : " 
             << tokenTypeToString(token.type) << endl;
    }
}

int main() {
    cout << "مترجم C++  ادخل الشفره ليتم التعرف عليها     (ادخل exit ) للخروج "  << endl;
    
    vector<string> lines;
    string line;
    size_t line_num = 1;
    
    while (true) {
        cout << "> ";
        getline(cin, line);
        
        if (line == "exit") {
            break;
        }
        
        lines.push_back(line);
        line_num++;
    }
    
    vector<Token> all_tokens;
    for (size_t i = 0; i < lines.size(); ++i) {
        vector<Token> line_tokens = tokenize(lines[i], i + 1);
        all_tokens.insert(all_tokens.end(), line_tokens.begin(), line_tokens.end());
    }
    
    cout << "\nنتيجة التحليل:\n";
    printTokens(all_tokens);
    
    return 0;
}