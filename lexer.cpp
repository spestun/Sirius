#include <bits/stdc++.h>


#define BUFF_SIZE 256

using std::string;
using std::vector;

bool ends_with(const string& str, const string& suffix) {
  if (suffix.length() > str.length()) {
      return false;
  }
  return str.compare(str.length() - suffix.length(), suffix.length(), suffix) == 0;
} 



enum class TokenKind {
  Identifier,
  Number, 
  StringLiteral, 

  Unknown,

  //kewords 
  

  //operators
  PLUS,
  MINUS,
  TIMES,
  SLASH,
  EQUALS, 


  //parenthesese
  LPAREN, 
  RPAREN
};


struct TokenDesc {
  TokenKind kind{};
  std::regex pattern{};
};

struct Token {
  TokenKind kind{};
  string value{};
};

const char* tokenKindToString(TokenKind kind) {
    switch (kind) {
        case TokenKind::Identifier:     return "Identifier";
        case TokenKind::Number:         return "Number";
        case TokenKind::StringLiteral:  return "StringLiteral";

        case TokenKind::Unknown:        return "UnknownSymbol";


        case TokenKind::PLUS:           return "PLUS";
        case TokenKind::MINUS:          return "MINUS";
        case TokenKind::TIMES:          return "TIMES";
        case TokenKind::SLASH:          return "SLASH";
        case TokenKind::EQUALS:         return "EQUALS";

        case TokenKind::LPAREN:         return "LPAREN";
        case TokenKind::RPAREN:         return "RPAREN";

        default:                        return "Unknown";
    }
}


std::ostream& operator<<(std::ostream& os, const Token& token) {
    os << "{ "
       << "<"  << tokenKindToString(token.kind) << ">, "
       << "\"" << token.value << "\" }";

    return os;
}

void printTokens(const vector<Token>& tokens) {
    for (const Token& token : tokens) {
        std::cout << token << '\n';
    }
}


//in order of priority 
vector<TokenDesc> descriptions{
  { TokenKind::Number,        std::regex{R"([[:digit:]]+)"} },
  { TokenKind::StringLiteral, std::regex{R"("([^"\\]|\\.)*")"} },
  
  { TokenKind::PLUS,          std::regex{R"(\+)"} },
  { TokenKind::MINUS,         std::regex{R"(-)"} },
  { TokenKind::TIMES,         std::regex{R"(\*)"} },
  { TokenKind::SLASH,         std::regex{R"(/)"} },
  { TokenKind::EQUALS,        std::regex{R"(=)"} },

  { TokenKind::LPAREN,        std::regex{R"(\()"} },
  { TokenKind::RPAREN,        std::regex{R"(\))"} },

  { TokenKind::Identifier,    std::regex{R"([[:alpha:]_][[:alnum:]_]*)"} }
};


bool is_whitespace(char c) {
  switch (c) {
    case ' ':  case '\f': case '\n':
    case '\r': case '\t': case '\v':
      return true;

    default:
      return false;
  }
}



vector<Token> tokenize_line(std::string_view line, vector<TokenDesc>& descriptions) {
  vector<Token> tokens;
  size_t pos{0}; 

  while (pos < line.size()) {
		if (is_whitespace(line[pos])) {
      ++pos;
      continue;
    }

    const char* first = line.data() + pos;
    const char* last  = line.data() + line.size();


    bool found_match{false};
    TokenKind best_kind{};
    size_t best_length{0};

    for (const TokenDesc& token_dsc : descriptions) {
			std::cmatch match;

      if (std::regex_search(first, last, match, token_dsc.pattern,
                            std::regex_constants::match_continuous)) {
      	size_t length = static_cast<size_t>(match.length());

        if (length == 0) {
        	throw std::runtime_error{"Token regex matched empty string"};
        }

        if (!found_match || length > best_length) {
        	found_match = true;
          best_kind = token_dsc.kind;
          best_length = length;
        }
     }
   }

  	if (!found_match) {
      tokens.push_back(Token{TokenKind::Unknown, std::string{line.substr(pos, 1)}});
      ++pos;
      continue;
  	}

  	tokens.push_back(Token{best_kind, string{line.substr(pos, best_length)}});
  	pos += best_length;
  }

  return tokens;
}



vector<Token> process_file(const string& filename) {
  std::ifstream file(filename);
  
  if (!file) {
    std::cout << "Could not open file \n";
    exit(1);
  }

  string line;
  vector<Token> file_tokens{};

  while (getline(file, line)) {
      vector<Token> line_tokens = tokenize_line(line, descriptions);
      file_tokens.insert(file_tokens.end(), 
                         std::make_move_iterator(line_tokens.begin()), 
                         std::make_move_iterator(line_tokens.end()));
    
  }

  file.close();
  return file_tokens;
}



int main (int argc, char* argv[]) {
  using std::cout;

  if (argc != 2) {
    cout << "Usage: ./parser <code.si>\n";
    return 0;
  }

  string filename = argv[1]; 

  if (filename.length() > BUFF_SIZE) {
    cout << "filename too large\n";
    return 0;
  }

  if (!ends_with(filename, ".si")) {
    cout << "filename must end in .si\n";
    return 0;
  } 


  vector<Token> file_tokens = process_file(filename);
	
	printTokens(file_tokens);

  return 0;
}
