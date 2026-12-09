#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <unordered_map>
#include <stdexcept>
#include <sstream>

using namespace std;

// أنواع الـ Tokens
enum class TokenType {
    INTEGER,       // أعداد صحيحة
    FLOAT,         // أعداد عشرية
    IDENTIFIER,    // متغيرات أو أسماء دوال
    KEYWORD,       // كلمات مفتاحية
    OPERATOR,      // عمليات حسابية أو منطقية
    LPAREN,        // (
    RPAREN,        // )
    LBRACE,        // {
    RBRACE,        // }
    SEMICOLON,     // ;
    ASSIGN,        // =
    EQUAL,         // ==
    NOTEQUAL,      // !=
    STRING,        // نصوص
    COMMA,         // ,
    EOF_TOKEN      // نهاية الملف
};

// هيكل الـ Token
struct Token {
    TokenType type;
    string value;
    int line;
    
    Token(TokenType type, const string& value, int line) 
        : type(type), value(value), line(line) {}
};

// فئة المحلل اللغوي
class Lexer {
private:
    string source;
    size_t pos;
    int line;
    char current_char;
    
    const unordered_map<string, TokenType> keywords = {
        {"if", TokenType::KEYWORD},
        {"else", TokenType::KEYWORD},
        {"while", TokenType::KEYWORD},
        {"for", TokenType::KEYWORD},
        {"int", TokenType::KEYWORD},
        {"float", TokenType::KEYWORD},
        {"string", TokenType::KEYWORD},
        {"return", TokenType::KEYWORD},
        {"cout", TokenType::KEYWORD},
        {"cin", TokenType::KEYWORD},
        {"endl", TokenType::KEYWORD}
    };
    
    const unordered_map<string, TokenType> multi_char_ops = {
        {"==", TokenType::EQUAL},
        {"!=", TokenType::NOTEQUAL},
        {"<<", TokenType::OPERATOR},
        {">>", TokenType::OPERATOR}
    };
    
    void advance() {
        if (pos + 1 < source.length()) {
            pos++;
            current_char = source[pos];
        } else {
            current_char = '\0';
        }
    }
    
    void skip_whitespace() {
        while (current_char != '\0' && isspace(current_char)) {
            if (current_char == '\n') line++;
            advance();
        }
    }
    
    void skip_comment() {
        if (current_char == '/') {
            advance();
            if (current_char == '/') {
                // تعليق سطر واحد
                while (current_char != '\0' && current_char != '\n') {
                    advance();
                }
                if (current_char == '\n') {
                    line++;
                    advance();
                }
            } else if (current_char == '*') {
                // تعليق متعدد الأسطر
                advance();
                while (current_char != '\0') {
                    if (current_char == '*' && pos + 1 < source.length() && source[pos+1] == '/') {
                        advance(); // تخطي *
                        advance(); // تخطي /
                        break;
                    }
                    if (current_char == '\n') line++;
                    advance();
                }
            } else {
                // ليس تعليقاً، تراجع
                pos--;
                current_char = source[pos];
            }
        }
    }
    
    string parse_number() {
        string result;
        bool has_decimal = false;
        
        while (current_char != '\0' && (isdigit(current_char) || current_char == '.')) {
            if (current_char == '.') {
                if (has_decimal) {
                    throw runtime_error("عدد غير صالح يحتوي على أكثر من فاصلة عشرية في السطر " + to_string(line));
                }
                has_decimal = true;
            }
            result += current_char;
            advance();
        }
        
        // إذا انتهى العدد بفاصلة عشرية
        if (has_decimal && result.back() == '.') {
            throw runtime_error("عدد غير صالح ينتهي بفاصلة عشرية في السطر " + to_string(line));
        }
        
        // إذا كان الحرف التالي حرفاً أو _
        if (current_char != '\0' && (isalpha(current_char) || current_char == '_')) {
            throw runtime_error("اسم متغير غير صالح يبدأ بأرقام في السطر " + to_string(line));
        }
        
        return result;
    }
    
    string parse_identifier() {
        string result;
        
        while (current_char != '\0' && (isalnum(current_char) || current_char == '_')) {
            result += current_char;
            advance();
        }
        
        return result;
    }
    
    string parse_string() {
        string result;
        advance(); // تخطي علامة التنصيص الافتتاحية
        
        while (current_char != '\0' && current_char != '"') {
            if (current_char == '\\') {
                advance(); // تخطي حرف الهروب
                if (current_char == '\0') break;
                
                switch (current_char) {
                    case 'n': result += '\n'; break;
                    case 't': result += '\t'; break;
                    case '"': result += '"'; break;
                    case '\\': result += '\\'; break;
                    default:
                        throw runtime_error("تسلسل هروب غير معروف في السطر " + to_string(line));
                }
            } else {
                result += current_char;
            }
            advance();
        }
        
        if (current_char != '"') {
            throw runtime_error("نص غير مغلق في السطر " + to_string(line));
        }
        
        advance(); // تخطي علامة التنصيص الختامية
        return result;
    }

public:
    Lexer(const string& source) 
        : source(source), pos(0), line(1), current_char(source.empty() ? '\0' : source[0]) {}
    
    Token get_next_token() {
        while (current_char != '\0') {
            if (isspace(current_char)) {
                skip_whitespace();
                continue;
            }
            
            if (current_char == '/') {
                skip_comment();
                continue;
            }
            
            if (isdigit(current_char)) {
                string num = parse_number();
                if (num.find('.') != string::npos) {
                    return Token(TokenType::FLOAT, num, line);
                }
                return Token(TokenType::INTEGER, num, line);
            }
            
            if (isalpha(current_char) || current_char == '_') {
                string ident = parse_identifier();
                auto it = keywords.find(ident);
                if (it != keywords.end()) {
                    return Token(it->second, ident, line);
                }
                return Token(TokenType::IDENTIFIER, ident, line);
            }
            
            if (current_char == '"') {
                return Token(TokenType::STRING, parse_string(), line);
            }
            
            // التحقق من المشغلين متعددي الأحرف
            if (current_char == '=' || current_char == '!' || current_char == '<' || current_char == '>') {
                string op(1, current_char);
                advance();
                if (current_char == '=') {
                    op += current_char;
                    advance();
                    auto it = multi_char_ops.find(op);
                    if (it != multi_char_ops.end()) {
                        return Token(it->second, op, line);
                    }
                } else {
                    if (op == "=") {
                        return Token(TokenType::ASSIGN, op, line);
                    }
                    return Token(TokenType::OPERATOR, op, line);
                }
            }
            
            // معالجة الرموز المفردة
            switch (current_char) {
                case '(': advance(); return Token(TokenType::LPAREN, "(", line);
                case ')': advance(); return Token(TokenType::RPAREN, ")", line);
                case '{': advance(); return Token(TokenType::LBRACE, "{", line);
                case '}': advance(); return Token(TokenType::RBRACE, "}", line);
                case ';': advance(); return Token(TokenType::SEMICOLON, ";", line);
                case ',': advance(); return Token(TokenType::COMMA, ",", line);
                case '+': advance(); return Token(TokenType::OPERATOR, "+", line);
                case '-': advance(); return Token(TokenType::OPERATOR, "-", line);
                case '*': advance(); return Token(TokenType::OPERATOR, "*", line);
                case '/': advance(); return Token(TokenType::OPERATOR, "/", line);
            }
            
            throw runtime_error("حرف غير متوقع '" + string(1, current_char) + 
                              "' في السطر " + to_string(line));
        }
        
        return Token(TokenType::EOF_TOKEN, "", line);
    }
    
    vector<Token> tokenize() {
        vector<Token> tokens;
        
        try {
            Token token = get_next_token();
            while (token.type != TokenType::EOF_TOKEN) {
                tokens.push_back(token);
                token = get_next_token();
            }
            tokens.push_back(token); // إضافة EOF
        } catch (const exception& e) {
            cerr << "خطأ في التحليل: " << e.what() << endl;
            tokens.clear();
        }
        
        return tokens;
    }
};

// دالة لتحويل نوع الـ Token إلى نص
string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::INTEGER: return "INTEGER";
        case TokenType::FLOAT: return "FLOAT";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::KEYWORD: return "KEYWORD";
        case TokenType::OPERATOR: return "OPERATOR";
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::LBRACE: return "LBRACE";
        case TokenType::RBRACE: return "RBRACE";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::ASSIGN: return "ASSIGN";
        case TokenType::EQUAL: return "EQUAL";
        case TokenType::NOTEQUAL: return "NOTEQUAL";
        case TokenType::STRING: return "STRING";
        case TokenType::COMMA: return "COMMA";
        case TokenType::EOF_TOKEN: return "EOF";
        default: return "UNKNOWN";
    }
}

// دالة لعرض الـ Tokens بطريقة منسقة
void display_tokens(const vector<Token>& tokens) {
    cout << "\n╔════════════╦═══════════════╦══════╗" << endl;
    cout << "║   النوع    ║     القيمة    ║ السطر ║" << endl;
    cout << "╠════════════╬═══════════════╬══════╣" << endl;
    
    for (const auto& token : tokens) {
        string type = tokenTypeToString(token.type);
        string value = token.value;
        
        // معالجة القيم الخاصة لعرضها بشكل أفضل
        if (token.type == TokenType::STRING) {
            value = "\"" + value + "\"";
        }
        
        printf("║ %-10s ║ %-13s ║ %4d ║\n", 
               type.c_str(), value.c_str(), token.line);
    }
    
    cout << "╚════════════╩═══════════════╩══════╝" << endl;
}

// دالة لقراءة الكود من المستخدم
string read_code() {
    cout << "أدخل الكود (اكتب 'end' في سطر جديد لإنهاء الإدخال):\n";
    string code;
    string line;
    
    while (true) {
        getline(cin, line);
        if (line == "end") {
            break;
        }
        code += line + "\n";
    }
    
    return code;
}

int main() {
    cout << "╔══════════════════════════════════╗" << endl;
    cout << "║        مترجم تحليل الشفرة       ║" << endl;
    cout << "╚══════════════════════════════════╝" << endl;
    
    while (true) {
        string code = read_code();
        
        if (code.empty()) {
            cout << "لم يتم إدخال أي كود." << endl;
            continue;
        }
        
        Lexer lexer(code);
        vector<Token> tokens = lexer.tokenize();
        
        if (!tokens.empty()) {
            display_tokens(tokens);
        } else {
            cout << "فشل التحليل بسبب وجود أخطاء." << endl;
        }
        
        cout << "\nهل تريد تحليل كود آخر؟ (y/n): ";
        char choice;
        cin >> choice;
        cin.ignore(); // تجاهل باقي الأحرف في buffer
        
        if (tolower(choice) != 'y') {
            break;
        }
    }
    
    cout << "شكراً لاستخدامك المترجم. وداعاً!" << endl;
    return 0;
}