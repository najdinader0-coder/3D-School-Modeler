#include "schoolc/parser.hpp"

#include <cctype>

namespace schoolc {

namespace {

struct SyntaxFailure {
    CompileError error;
};

std::string lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

bool isKeyword(const Token& t, const char* word) {
    return t.type == TokenType::Keyword && t.lexeme == word;
}

bool isRoomType(const Token& t) {
    return isKeyword(t, "CLASSROOM") || isKeyword(t, "LIBRARY") || isKeyword(t, "LAB") ||
           isKeyword(t, "OFFICE") || isKeyword(t, "HALLWAY");
}

bool isOpeningKeyword(const Token& t) { return isKeyword(t, "DOOR") || isKeyword(t, "WINDOW"); }

bool isDirection(const Token& t) {
    return isKeyword(t, "NORTH") || isKeyword(t, "SOUTH") || isKeyword(t, "EAST") ||
           isKeyword(t, "WEST");
}

std::string describe(const Token& t) {
    if (t.type == TokenType::EndOfFile) return "end of input";
    return "'" + t.lexeme + "'";
}

// A terminal symbol of the derivation tree.
ParseNode leaf(const Token& t) {
    ParseNode n;
    switch (t.type) {
        case TokenType::Identifier: n.label = "Identifier: " + t.lexeme; break;
        case TokenType::Integer: n.label = "Integer: " + t.lexeme; break;
        case TokenType::EndOfFile: n.label = "EOF"; break;
        default: n.label = t.lexeme; break;
    }
    return n;
}

class Parser {
public:
    explicit Parser(const std::vector<Token>& tokens) : tokens_(tokens) {
        if (tokens_.empty() || tokens_.back().type != TokenType::EndOfFile)
            tokens_.push_back({TokenType::EndOfFile, "", 1, 1});
    }
 
    ParseResult run() {
        ParseResult result;
        try {
            ParseNode root;
            root.label = "Program";

            expectKeyword("SCHOOL", root);
            Token name = expectIdentifier(root);
            ast_.name = name.lexeme;
            expectPunct(TokenType::LBrace, "'{'", root);

            parseSize(root);

            if (!isRoomType(cur()))
                failExpected("a room declaration (CLASSROOM, LIBRARY, LAB, OFFICE or HALLWAY)");
            while (isRoomType(cur())) parseRoom(root);
            while (isOpeningKeyword(cur())) parseOpening(root);

            if (isRoomType(cur()))
                fail("UNEXPECTED_TOKEN",
                     "Room declarations must come before all DOOR and WINDOW declarations.");
            if (cur().type != TokenType::RBrace) failExpected("'DOOR', 'WINDOW' or '}'");
            expectPunct(TokenType::RBrace, "'}'", root);

            if (cur().type != TokenType::EndOfFile) failExpected("end of input");
            root.children.push_back(leaf(cur()));

            result.success = true;
            result.ast = ast_;
            result.tree = root;
        } catch (const SyntaxFailure& f) {
            result.errors.push_back(f.error);
        }
        return result;
    }

private:
    std::vector<Token> tokens_;
    size_t pos_ = 0;
    SchoolAst ast_;

    const Token& cur() const { return tokens_[pos_]; }
    void next() {
        if (cur().type != TokenType::EndOfFile) ++pos_;
    }

    [[noreturn]] void fail(const std::string& code, const std::string& message) {
        throw SyntaxFailure{{Stage::Syntax, code, message, cur().line, cur().column}};
    }

    [[noreturn]] void failExpected(const std::string& what) {
        fail(cur().type == TokenType::EndOfFile ? "UNEXPECTED_EOF" : "UNEXPECTED_TOKEN",
             "Expected " + what + " but found " + describe(cur()) + ".");
    }

    void expectKeyword(const char* word, ParseNode& parent) {
        if (!isKeyword(cur(), word)) failExpected(std::string("'") + word + "'");
        parent.children.push_back(leaf(cur()));
        next();
    }

    void expectPunct(TokenType type, const char* what, ParseNode& parent) {
        if (cur().type != type) failExpected(what);
        parent.children.push_back(leaf(cur()));
        next();
    }

    Token expectIdentifier(ParseNode& parent) {
        if (cur().type == TokenType::Keyword)
            fail("UNEXPECTED_TOKEN",
                 "Expected an identifier but found '" + cur().lexeme + "', which is a reserved word.");
        if (cur().type != TokenType::Identifier) failExpected("an identifier");
        Token t = cur();
        parent.children.push_back(leaf(t));
        next();
        return t;
    }

    int expectInteger(ParseNode& parent) {
        if (cur().type != TokenType::Integer) failExpected("an integer");
        int value = std::stoi(cur().lexeme);  // lexer limits integers to 9 digits
        parent.children.push_back(leaf(cur()));
        next();
        return value;
    }

    void parseSize(ParseNode& parent) {
        ParseNode node;
        node.label = "SizeDeclaration";
        ast_.sizeLine = cur().line;
        ast_.sizeColumn = cur().column;
        expectKeyword("SIZE", node);
        ast_.width = expectInteger(node);
        ast_.depth = expectInteger(node);
        expectPunct(TokenType::Semicolon, "';'", node);
        parent.children.push_back(node);
    }

   
    void parseRoom(ParseNode& parent) {
        ParseNode node;
        node.label = "RoomDeclaration";
        RoomDecl room;

        room.line = cur().line;
        room.column = cur().column;
        room.type = lower(cur().lexeme);
        ParseNode typeNode;
        typeNode.label = "RoomType";
        typeNode.children.push_back(leaf(cur()));
        node.children.push_back(typeNode);
        next();

        Token id = expectIdentifier(node);
        room.id = id.lexeme;
        room.idLine = id.line;
        room.idColumn = id.column;

        expectKeyword("AT", node);
        room.x = expectInteger(node);
        room.z = expectInteger(node);
        expectKeyword("SIZE", node);
        room.width = expectInteger(node);
        room.depth = expectInteger(node);
        expectKeyword("HEIGHT", node);
        room.height = expectInteger(node);
        expectPunct(TokenType::Semicolon, "';'", node);

        ast_.rooms.push_back(room);
        parent.children.push_back(node);
    }

 
    void parseOpening(ParseNode& parent) {
        ParseNode node;
        node.label = "OpeningDeclaration";
        OpeningDecl opening;

        opening.line = cur().line;
        opening.column = cur().column;
        opening.type = lower(cur().lexeme);
        node.children.push_back(leaf(cur()));
        next();

        Token room = expectIdentifier(node);
        opening.roomId = room.lexeme;
        opening.roomLine = room.line;
        opening.roomColumn = room.column;

        if (!isDirection(cur())) failExpected("a direction (NORTH, SOUTH, EAST or WEST)");
        opening.side = cur().lexeme;
        ParseNode dirNode;
        dirNode.label = "Direction";
        dirNode.children.push_back(leaf(cur()));
        node.children.push_back(dirNode);
        next();

        expectPunct(TokenType::Semicolon, "';'", node);

        ast_.openings.push_back(opening);
        parent.children.push_back(node);
    }
};

}  

ParseResult parse(const std::vector<Token>& tokens) {
    Parser parser(tokens);
    return parser.run();
}

}  