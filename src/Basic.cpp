#include <iostream>
#include <memory>
#include <string>

#include "Lexer.hpp"
#include "Parser.hpp"
#include "Program.hpp"
#include "Token.hpp"
#include "utils/Error.hpp"

const std::string help = R"(支持的命令:
  RUN - 开始执行程序
  LIST - 列出当前所有的程序行
  CLEAR - 清除当前所有的程序行
  QUIT - 退出解释器
  HELP - 打印帮助信息

程序指令:
  [行号] REM <注释> - 注释行
  [行号] LET <变量> = <表达式> - 赋值语句
  [行号] PRINT <表达式> - 打印表达式值
  [行号] INPUT <变量> - 输入变量值
  [行号] END - 结束程序
  [行号] GOTO <行号> - 跳转到指定行
  [行号] IF <表达式1> <操作符> <表达式2> THEN <行号> - 条件跳转
  [行号] INDENT - 进入新的作用域块
  [行号] DEDENT - 退出当前作用域块

立即执行指令 (不带行号):
  LET <变量> = <表达式>
  PRINT <表达式>
  INPUT <变量>
  INDENT
  DEDENT
)";

int main() {
  Lexer lexer;
  Parser parser;
  Program program;

  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }
    try {
      // TODO: The main function.
      // 立即执行的操作
      TokenStream tokens = lexer.tokenize(line);
      const Token* firstToken = tokens.peek();
      if (firstToken != nullptr) {
        switch (firstToken->type) {
          case TokenType::RUN:
            program.run();
            continue;
          case TokenType::LIST:
            program.list();
            continue;
          case TokenType::CLEAR:
            program.clear();
            continue;
          case TokenType::QUIT:
            return 0;
          case TokenType::HELP:
            std::cout << help;
            continue;
          default:
            break;
        }
      }

      ParsedLine parsed = parser.parseLine(tokens, line);
      std::optional<int> num = parsed.getLine();
      if (num.has_value()) {
        if (num <= 0) {
          throw BasicError("LINE NUMBER ERROR");
        }
        if (parsed.getStatement() != nullptr) {
          program.addStmt(num.value(),
                          parsed.fetchStatement());  // fetch而非get，否则record
                                                     // delete时double delete
        } else {
          program.removeStmt(num.value());
        }
      } else {
        program.execute(parsed.getStatement());  // 立即执行的命令
      }
    } catch (const BasicError& e) {
      std::cout << e.message() << "\n";
    }
  }
  return 0;
}