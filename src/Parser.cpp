#include "Parser.hpp"
#include "Lexer.hpp"
#include "StandardLibrary.hpp"
#include "Diagnostic.hpp"
#include <fstream>

Parser::Parser(std::vector<Token> tokens)
    : tokens_(std::move(tokens)), cursor_(0), anonFnCounter_(0) {
    functionArity_["read"] = 1;
    functionArity_["write"] = 2;
    functionArity_["app"] = 1;
    functionArity_["window"] = 2;
    functionArity_["run"] = 0;
    functionArity_["send"] = 2;
    functionArity_["new"] = 0;
    functionArity_["input"] = 1;
    functionArity_["ask"] = 1;
    functionArity_["io.input"] = 1;
    functionArity_["io.ask"] = 1;
    functionArity_["io.read"] = 1;
    functionArity_["io.write"] = 2;
    functionArity_["io.print"] = 1;
    functionArity_["math.sqrt"] = 1;
    functionArity_["math.abs"] = 1;
    functionArity_["math.pow"] = 2;
    functionArity_["math.floor"] = 1;
    functionArity_["math.ceil"] = 1;
    functionArity_["math.round"] = 1;
    functionArity_["math.min"] = 2;
    functionArity_["math.max"] = 2;
    functionArity_["math.random"] = 0;
    functionArity_["random"] = 0;
    functionArity_["math.random_seed"] = 1;
    functionArity_["math.randomSeed"] = 1;
    functionArity_["math.seed"] = 1;
    functionArity_["random_seed"] = 1;
    functionArity_["seed"] = 1;
    functionArity_["math.sin"] = 1;
    functionArity_["math.cos"] = 1;
    functionArity_["math.tan"] = 1;
    functionArity_["time.sleep"] = 1;
    functionArity_["time.now"] = 0;
    functionArity_["net.get"] = 1;
    functionArity_["net.send"] = 2;
    functionArity_["http.get"] = 1;
    functionArity_["http.send"] = 2;
    functionArity_["gui.app"] = 1;
    functionArity_["gui.window"] = 2;
    functionArity_["gui.run"] = 0;
    functionArity_["len"] = 1;
    functionArity_["push"] = 2;
    functionArity_["pop"] = 1;
    functionArity_["str"] = 1;
    functionArity_["int"] = 1;
    functionArity_["float"] = 1;
    functionArity_["lower"] = 1;
    functionArity_["to_lower"] = 1;
    functionArity_["lowercase"] = 1;
    functionArity_["kecil"] = 1;
    functionArity_["upper"] = 1;
    functionArity_["to_upper"] = 1;
    functionArity_["uppercase"] = 1;
    functionArity_["kapital"] = 1;
    functionArity_["case_sensitive"] = 2;
    functionArity_["caseSensitive"] = 2;
    functionArity_["case_sensitif"] = 2;
    functionArity_["caseSensitif"] = 2;
    functionArity_["casesensitive"] = 2;
    functionArity_["casesensitif"] = 2;
    functionArity_["case"] = 2;
    functionArity_["incase_sensitive"] = 2;
    functionArity_["incaseSensitive"] = 2;
    functionArity_["incase_sensitif"] = 2;
    functionArity_["incaseSensitif"] = 2;
    functionArity_["incasesensitive"] = 2;
    functionArity_["incasesensitif"] = 2;
    functionArity_["incase"] = 2;
    functionArity_["icase"] = 2;
    functionArity_["iequals"] = 2;
    functionArity_["iequal"] = 2;
    functionArity_["str.lower"] = 1;
    functionArity_["str.upper"] = 1;
    functionArity_["str.case_sensitive"] = 2;
    functionArity_["str.incase_sensitive"] = 2;
    functionArity_["str.split"] = 2;
    functionArity_["str.join"] = 2;
    functionArity_["str.replace"] = 3;
    functionArity_["str.trim"] = 1;
    functionArity_["str.startswith"] = 2;
    functionArity_["str.endswith"] = 2;
    functionArity_["str.contains"] = 2;
    functionArity_["str.find"] = 2;

    functionArity_["math.asin"] = 1;
    functionArity_["math.acos"] = 1;
    functionArity_["math.atan"] = 1;
    functionArity_["math.atan2"] = 2;
    functionArity_["math.sinh"] = 1;
    functionArity_["math.cosh"] = 1;
    functionArity_["math.tanh"] = 1;
    functionArity_["math.exp"] = 1;
    functionArity_["math.log"] = 1;
    functionArity_["math.log10"] = 1;
    functionArity_["math.log2"] = 1;
    functionArity_["math.degrees"] = 1;
    functionArity_["math.radians"] = 1;
    functionArity_["math.hypot"] = 2;
    functionArity_["math.trunc"] = 1;
    functionArity_["math.clamp"] = 3;

    functionArity_["time.time"] = 0;
    functionArity_["time.time_ns"] = 0;
    functionArity_["time.sleep_s"] = 1;
    functionArity_["time.format"] = 1;

    functionArity_["os.getcwd"] = 0;
    functionArity_["os.chdir"] = 1;
    functionArity_["os.listdir"] = 1;
    functionArity_["os.mkdir"] = 1;
    functionArity_["os.makedirs"] = 1;
    functionArity_["os.remove"] = 1;
    functionArity_["os.unlink"] = 1;
    functionArity_["os.rmdir"] = 1;
    functionArity_["os.removedirs"] = 1;
    functionArity_["os.rmtree"] = 1;
    functionArity_["os.rename"] = 2;
    functionArity_["os.system"] = 1;
    functionArity_["os.popen"] = 1;
    functionArity_["os.getenv"] = 1;
    functionArity_["os.setenv"] = 2;
    functionArity_["os.putenv"] = 2;
    functionArity_["os.unsetenv"] = 1;
    functionArity_["os.getpid"] = 0;
    functionArity_["os.cpu_count"] = 0;
    functionArity_["os.exit"] = 1;
    functionArity_["os.exists"] = 1;
    functionArity_["os.isfile"] = 1;
    functionArity_["os.isdir"] = 1;
    functionArity_["os.getsize"] = 1;

    functionArity_["os.path.exists"] = 1;
    functionArity_["os.path.isfile"] = 1;
    functionArity_["os.path.isdir"] = 1;
    functionArity_["os.path.getsize"] = 1;
    functionArity_["os.path.join"] = 2;
    functionArity_["os.path.basename"] = 1;
    functionArity_["os.path.dirname"] = 1;
    functionArity_["os.path.abspath"] = 1;
    functionArity_["os.path.splitext"] = 1;
    functionArity_["os.path.isabs"] = 1;

    functionArity_["path.exists"] = 1;
    functionArity_["path.isfile"] = 1;
    functionArity_["path.isdir"] = 1;
    functionArity_["path.getsize"] = 1;
    functionArity_["path.join"] = 2;
    functionArity_["path.basename"] = 1;
    functionArity_["path.dirname"] = 1;
    functionArity_["path.abspath"] = 1;
    functionArity_["path.splitext"] = 1;
    functionArity_["path.isabs"] = 1;

    functionArity_["sys.exit"] = 1;
    functionArity_["sys.getpid"] = 0;
    functionArity_["sys.stdout_write"] = 1;
    functionArity_["sys.stderr_write"] = 1;

    functionArity_["json.dumps"] = 1;
    functionArity_["json.loads"] = 1;
    functionArity_["json.stringify"] = 1;
    functionArity_["json.parse"] = 1;
}

bool Parser::isAtEnd() const {
    return cursor_ >= tokens_.size() || tokens_[cursor_].type == TokenType::END_OF_FILE;
}

const Token& Parser::peek() const {
    if (cursor_ >= tokens_.size()) return tokens_.back();
    return tokens_[cursor_];
}

const Token& Parser::peekNext() const {
    if (cursor_ + 1 >= tokens_.size()) return tokens_.back();
    return tokens_[cursor_ + 1];
}

const Token& Parser::previous() const {
    if (cursor_ == 0) return tokens_[0];
    return tokens_[cursor_ - 1];
}

const Token& Parser::advance() {
    if (!isAtEnd()) cursor_++;
    return previous();
}

bool Parser::check(TokenType type) const {
    if (isAtEnd()) return type == TokenType::END_OF_FILE;
    return peek().type == type;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

void Parser::skipNewlines() {
    while (check(TokenType::NEWLINE)) {
        advance();
    }
}

bool Parser::isIndexOrPropAssign() const {
    if (cursor_ >= tokens_.size() || tokens_[cursor_].type != TokenType::IDENTIFIER) return false;
    size_t i = cursor_ + 1;
    bool hasAccess = false;
    while (i < tokens_.size()) {
        if (tokens_[i].type == TokenType::LBRACKET) {
            hasAccess = true;
            int depth = 1;
            i++;
            while (i < tokens_.size() && depth > 0) {
                if (tokens_[i].type == TokenType::LBRACKET) depth++;
                else if (tokens_[i].type == TokenType::RBRACKET) depth--;
                i++;
            }
        } else if (tokens_[i].type == TokenType::DOT) {
            hasAccess = true;
            i++;
            if (i < tokens_.size() && tokens_[i].type == TokenType::IDENTIFIER) {
                i++;
            } else {
                return false;
            }
        } else {
            break;
        }
    }
    return hasAccess && (i < tokens_.size() && (
        tokens_[i].type == TokenType::ASSIGN ||
        tokens_[i].type == TokenType::PLUS_ASSIGN ||
        tokens_[i].type == TokenType::MINUS_ASSIGN ||
        tokens_[i].type == TokenType::STAR_ASSIGN ||
        tokens_[i].type == TokenType::SLASH_ASSIGN ||
        tokens_[i].type == TokenType::PERCENT_ASSIGN));
}

void Parser::reportError(const std::string& message, const Token& token, const std::string& customRecommendation, const std::string& customHint) {
    std::string rec = customRecommendation;
    if (rec.empty() && !token.lexeme.empty()) {
        std::string sug = Diagnostic::suggestSimilar(token.lexeme, Diagnostic::getKeywords());
        if (!sug.empty()) {
            rec = "Apakah maksud Anda '" + sug + "'?";
        }
    }
    int len = std::max(1, static_cast<int>(token.lexeme.size()));
    errors_.push_back(Diagnostic::format("SyntaxError", message, token.line, token.column, len, rec, customHint));
}

std::unique_ptr<BlockStmt> Parser::parseProgram() {
    auto block = std::make_unique<BlockStmt>();
    while (!isAtEnd()) {
        skipNewlines();
        if (isAtEnd()) break;
        size_t prevCursor = cursor_;
        auto stmt = parseStatement();
        if (stmt) {
            block->statements.push_back(std::move(stmt));
        }
        if (cursor_ == prevCursor && !isAtEnd()) {
            advance();
        }
    }
    for (auto& fn : hoistedAnonFns_) {
        block->statements.insert(block->statements.begin(), std::move(fn));
    }
    hoistedAnonFns_.clear();
    return block;
}

std::unique_ptr<BlockStmt> Parser::parseBlock(bool stopAtElse) {
    auto block = std::make_unique<BlockStmt>();
    skipNewlines();

    while (!isAtEnd()) {
        skipNewlines();
        if (isAtEnd()) break;
        if (check(TokenType::END)) break;
        if (stopAtElse && (check(TokenType::ELSE) || check(TokenType::ELIF))) break;

        size_t prevCursor = cursor_;
        auto stmt = parseStatement();
        if (stmt) {
            block->statements.push_back(std::move(stmt));
        }
        if (cursor_ == prevCursor && !isAtEnd()) {
            advance();
        }
    }

    return block;
}

std::unique_ptr<Stmt> Parser::parseStatement() {
    skipNewlines();
    if (isAtEnd()) return nullptr;

    if (check(TokenType::IDENTIFIER)) {
        const Token& curTok = peek();
        const Token& nextTok = peekNext();
        if (nextTok.type != TokenType::ASSIGN && nextTok.type != TokenType::DOT && nextTok.type != TokenType::LBRACKET &&
            nextTok.type != TokenType::LPAREN &&
            nextTok.type != TokenType::PLUS_ASSIGN && nextTok.type != TokenType::MINUS_ASSIGN &&
            nextTok.type != TokenType::STAR_ASSIGN && nextTok.type != TokenType::SLASH_ASSIGN &&
            nextTok.type != TokenType::PERCENT_ASSIGN) {
            if (curTok.lexeme.size() >= 3 && functionArity_.find(curTok.lexeme) == functionArity_.end()) {
                int maxDist = (curTok.lexeme.size() <= 4) ? 1 : 2;
                std::string match = Diagnostic::suggestSimilar(curTok.lexeme, Diagnostic::getStatementKeywords(), maxDist);
                if (!match.empty()) {
                    reportError("Keyword '" + curTok.lexeme + "' tidak dikenali", curTok, "Apakah maksud Anda '" + match + "'?");
                    advance();
                    while (!check(TokenType::NEWLINE) && !check(TokenType::DEDENT) && !isAtEnd()) {
                        advance();
                    }
                    if (check(TokenType::NEWLINE)) advance();
                    return nullptr;
                }
            }
        }
    }

    switch (peek().type) {
        case TokenType::PRINT: return parsePrint(false);
        case TokenType::SILENT_PRINT: return parsePrint(true);
        case TokenType::WRITE: return parseWrite();
        case TokenType::APP: return parseApp();
        case TokenType::WINDOW: return parseWindow();
        case TokenType::RUN: return parseRun();
        case TokenType::SET: return parseSet();
        case TokenType::USE: return parseUse();
        case TokenType::IF: return parseIf();
        case TokenType::LOOP: return parseLoop();
        case TokenType::WHILE: return parseWhile();
        case TokenType::FOR: return parseFor();
        case TokenType::REPEAT: return parseRepeat();
        case TokenType::MATCH: return parseMatch();
        case TokenType::VAR: {
            advance(); // consume 'var' or 'let'
            return parseAssignmentOrExpr();
        }
        case TokenType::FN: return parseFnDecl();
        case TokenType::RETURN: return parseReturn();
        case TokenType::BREAK: return parseBreak();
        case TokenType::CONTINUE: return parseContinue();
        case TokenType::ELSE: {
            reportError("Blok 'else' tanpa pasangan 'if'", peek(), "", "Pastikan blok 'else' diawali dengan blok 'if'.");
            advance();
            return nullptr;
        }
        case TokenType::ELIF: {
            reportError("Blok 'elif' atau 'elseif' tanpa pasangan 'if'", peek(), "", "Pastikan blok 'elseif'/'elif' didahului dengan 'if'.");
            advance();
            return nullptr;
        }
        case TokenType::END: {
            reportError("Kata kunci 'end' tidak terduga tanpa pembuka blok ('if', 'while', 'for', 'loop', atau 'def'/'fn')", peek(), "Hapus 'end' yang berlebih.", "Setiap kata kunci 'end' harus berpasangan dengan blok kontrol yang sesuai.");
            advance();
            return nullptr;
        }
        case TokenType::DEDENT: {
            advance();
            return nullptr;
        }
        case TokenType::INDENT: {
            advance();
            return nullptr;
        }
        default: return parseAssignmentOrExpr();
    }
}

std::unique_ptr<Stmt> Parser::parsePrint(bool silent) {
    int line = advance().line;
    std::vector<std::unique_ptr<Expr>> args;

    if (match(TokenType::LPAREN)) {
        while (!check(TokenType::RPAREN) && !isAtEnd()) {
            skipNewlines();
            if (check(TokenType::RPAREN) || isAtEnd()) break;
            auto expr = parseExpression();
            if (expr) {
                args.push_back(std::move(expr));
            }
            skipNewlines();
            if (!match(TokenType::COMMA)) break;
            skipNewlines();
        }
        if (!match(TokenType::RPAREN)) {
            reportError("Expected closing ')' after print arguments", peek());
        }
    } else {
        while (!check(TokenType::NEWLINE) && !check(TokenType::DEDENT) && !check(TokenType::END) && !isAtEnd()) {
            match(TokenType::COMMA);
            if (check(TokenType::NEWLINE) || check(TokenType::DEDENT) || check(TokenType::END) || isAtEnd()) break;
            auto expr = parseExpression();
            if (expr) {
                args.push_back(std::move(expr));
            }
            match(TokenType::COMMA);
        }
    }
    if (check(TokenType::NEWLINE)) advance();
    return std::make_unique<PrintStmt>(std::move(args), line, 0, silent);
}

std::unique_ptr<Stmt> Parser::parseWrite() {
    int line = advance().line;
    std::unique_ptr<Expr> path;
    std::unique_ptr<Expr> content;
    if (match(TokenType::LPAREN)) {
        path = parseExpression();
        match(TokenType::COMMA);
        content = parseExpression();
        if (!match(TokenType::RPAREN)) {
            reportError("Expected closing ')' in write", peek());
        }
    } else {
        path = parseUnary();
        match(TokenType::COMMA);
        content = parseExpression();
    }
    if (check(TokenType::NEWLINE)) advance();
    return std::make_unique<WriteStmt>(std::move(path), std::move(content), line);
}

std::unique_ptr<Stmt> Parser::parseApp() {
    int line = advance().line;
    std::unique_ptr<Expr> title;
    if (match(TokenType::LPAREN)) {
        title = parseExpression();
        if (!match(TokenType::RPAREN)) {
            reportError("Expected closing ')' in app", peek());
        }
    } else {
        title = parseExpression();
    }
    if (check(TokenType::NEWLINE)) advance();
    return std::make_unique<AppStmt>(std::move(title), line);
}

std::unique_ptr<Stmt> Parser::parseWindow() {
    int line = advance().line;
    std::unique_ptr<Expr> width;
    std::unique_ptr<Expr> height;
    if (match(TokenType::LPAREN)) {
        width = parseExpression();
        match(TokenType::COMMA);
        height = parseExpression();
        if (!match(TokenType::RPAREN)) {
            reportError("Expected closing ')' in window", peek());
        }
    } else {
        width = parseUnary();
        match(TokenType::COMMA);
        height = parseUnary();
    }
    if (check(TokenType::NEWLINE)) advance();
    return std::make_unique<WindowStmt>(std::move(width), std::move(height), line);
}

std::unique_ptr<Stmt> Parser::parseRun() {
    int line = advance().line;
    std::unique_ptr<Expr> duration = nullptr;
    if (match(TokenType::LPAREN)) {
        if (!check(TokenType::RPAREN)) {
            duration = parseExpression();
        }
        if (!match(TokenType::RPAREN)) {
            reportError("Expected closing ')' in run", peek());
        }
    } else if (!check(TokenType::NEWLINE) && !check(TokenType::DEDENT) && !check(TokenType::END) && !isAtEnd()) {
        duration = parseExpression();
    }
    if (check(TokenType::NEWLINE)) advance();
    return std::make_unique<RunStmt>(std::move(duration), line);
}

std::unique_ptr<Stmt> Parser::parseSet() {
    int line = advance().line;
    auto target = parseUnary();
    match(TokenType::COMMA);
    auto prop = parseUnary();
    match(TokenType::COMMA);
    auto val = parseExpression();
    if (check(TokenType::NEWLINE)) advance();
    return std::make_unique<SetStmt>(std::move(target), std::move(prop), std::move(val), line);
}

std::unique_ptr<Stmt> Parser::parseUse() {
    int line = advance().line;
    std::string mod;
    if (check(TokenType::STRING) || check(TokenType::IDENTIFIER)) {
        mod = advance().lexeme;
    }
    if (check(TokenType::NEWLINE)) advance();
    if (!mod.empty() && mod != "io" && mod != "math" && mod != "time" && mod != "net" && mod != "http" && mod != "gui" && mod != "str" && mod != "string" && mod != "os" && mod != "sys" && mod != "json" && mod != "path") {
        std::string filename = mod;
        if (filename.size() < 4 || (filename.substr(filename.size() - 4) != ".fsn" && filename.substr(filename.size() - 4) != ".eas")) {
            std::ifstream testFsn(filename + ".fsn");
            if (testFsn.good()) {
                filename += ".fsn";
            } else {
                filename += ".eas";
            }
        }
        Value content = StandardLibrary::readFile(filename);
        if (!content.strVal.empty()) {
            Lexer subLex(content.strVal);
            auto subToks = subLex.tokenize();
            if (!subLex.hasErrors()) {
                Parser subParser(std::move(subToks));
                auto subAst = subParser.parseProgram();
                if (subAst) {
                    for (const auto& s : subAst->statements) {
                        if (auto* fn = dynamic_cast<FnDeclStmt*>(s.get())) {
                            functionArity_[fn->name] = static_cast<int>(fn->params.size());
                        }
                    }
                }
            }
        }
    }
    return std::make_unique<UseStmt>(std::move(mod), line);
}

std::unique_ptr<Stmt> Parser::parseIf(bool isElif) {
    Token keywordTok = advance();
    int line = keywordTok.line;
    auto condition = parseExpression();
    if (!condition) {
        reportError("Expected condition expression after '" + keywordTok.lexeme + "'", peek());
    }
    if (match(TokenType::THEN)) {}
    if (check(TokenType::NEWLINE)) advance();
    auto thenBranch = parseBlock(true);
    skipNewlines();

    if (check(TokenType::END)) {
        size_t lookahead = cursor_ + 1;
        while (lookahead < tokens_.size() && tokens_[lookahead].type == TokenType::NEWLINE) lookahead++;
        if (lookahead < tokens_.size() && (tokens_[lookahead].type == TokenType::ELSE || tokens_[lookahead].type == TokenType::ELIF)) {
            advance();
            skipNewlines();
        }
    }

    std::unique_ptr<BlockStmt> elseBranch = nullptr;
    if (check(TokenType::ELIF)) {
        auto ifStmt = parseIf(true);
        auto blk = std::make_unique<BlockStmt>();
        blk->statements.push_back(std::move(ifStmt));
        elseBranch = std::move(blk);
    } else if (match(TokenType::ELSE)) {
        if (check(TokenType::IF) || check(TokenType::ELIF)) {
            auto ifStmt = parseIf(true);
            auto blk = std::make_unique<BlockStmt>();
            blk->statements.push_back(std::move(ifStmt));
            elseBranch = std::move(blk);
        } else {
            if (check(TokenType::NEWLINE)) advance();
            elseBranch = parseBlock(false);
        }
    }

    if (!isElif) {
        skipNewlines();
        if (!match(TokenType::END)) {
            reportError("Diharapkan 'end' untuk menutup blok 'if'", peek(), "Tambahkan 'end' di akhir blok 'if'.", "Setiap blok kontrol 'if' wajib ditutup dengan kata kunci 'end' (gaya Lua).");
        }
    }
    return std::make_unique<IfStmt>(std::move(condition), std::move(thenBranch), std::move(elseBranch), line);
}

std::unique_ptr<Stmt> Parser::parseLoop() {
    int line = advance().line;
    auto count = parseExpression();
    if (match(TokenType::DO)) {}
    if (check(TokenType::NEWLINE)) advance();
    auto body = parseBlock(false);
    skipNewlines();
    if (!match(TokenType::END)) {
        reportError("Diharapkan 'end' untuk menutup blok 'loop'", peek(), "Tambahkan 'end' di akhir blok 'loop'.", "Setiap blok 'loop' wajib ditutup dengan kata kunci 'end' (gaya Lua).");
    }
    return std::make_unique<LoopStmt>(std::move(count), std::move(body), line);
}

std::unique_ptr<Stmt> Parser::parseWhile() {
    int line = advance().line;
    auto condition = parseExpression();
    if (match(TokenType::DO)) {}
    if (check(TokenType::NEWLINE)) advance();
    auto body = parseBlock(false);
    skipNewlines();
    if (!match(TokenType::END)) {
        reportError("Diharapkan 'end' untuk menutup blok 'while'", peek(), "Tambahkan 'end' di akhir blok 'while'.", "Setiap blok 'while' wajib ditutup dengan kata kunci 'end' (gaya Lua).");
    }
    return std::make_unique<WhileStmt>(std::move(condition), std::move(body), line);
}

std::unique_ptr<Stmt> Parser::parseFor() {
    Token forTok = advance();
    int line = forTok.line;

    if (!check(TokenType::IDENTIFIER)) {
        reportError("Diharapkan nama variabel loop setelah 'for'", peek(), "Contoh: 'for i = 1, 10 do' atau 'for item in list do'");
        return nullptr;
    }

    std::string varName = advance().lexeme;

    // 1. For-in loop: for item in iterable [do] ... end
    if (match(TokenType::IN)) {
        auto iterExpr = parseExpression();
        if (match(TokenType::DO)) {}
        if (check(TokenType::NEWLINE)) advance();
        auto userBody = parseBlock(false);
        skipNewlines();
        if (!match(TokenType::END)) {
            reportError("Diharapkan 'end' untuk menutup blok 'for'", peek(), "Tambahkan 'end' di akhir blok 'for'.", "Setiap blok 'for' wajib ditutup dengan kata kunci 'end' (gaya Lua).");
        }
        if (auto* rangeExpr = dynamic_cast<RangeExpr*>(iterExpr.get())) {
            return std::make_unique<ForStmt>(
                varName, std::move(rangeExpr->start), std::move(rangeExpr->end),
                std::make_unique<LiteralExpr>(Value(static_cast<int64_t>(1)), line),
                rangeExpr->inclusive, std::move(userBody), line);
        }
        return std::make_unique<ForInStmt>(varName, std::move(iterExpr), std::move(userBody), line);
    }

    // 2. Numeric for: for i = start, end [, step] [do] ... end
    // or: for i = start to end [step s] [do] ... end
    bool isToOnly = (check(TokenType::IDENTIFIER) && peek().lexeme == "to");
    if (match(TokenType::ASSIGN) || isToOnly) {
        std::unique_ptr<Expr> startExpr = nullptr;
        if (isToOnly) {
            advance(); // consume 'to'
            startExpr = std::make_unique<LiteralExpr>(Value(static_cast<int64_t>(1)), line);
        } else {
            startExpr = parseExpression();
            if (check(TokenType::IDENTIFIER) && peek().lexeme == "to") {
                advance(); // consume 'to'
            } else {
                match(TokenType::COMMA);
            }
        }

        auto endExpr = parseExpression();
        std::unique_ptr<Expr> stepExpr = nullptr;

        if (match(TokenType::COMMA)) {
            stepExpr = parseExpression();
        } else if (check(TokenType::IDENTIFIER) && peek().lexeme == "step") {
            advance(); // consume 'step'
            stepExpr = parseExpression();
        } else {
            stepExpr = std::make_unique<LiteralExpr>(Value(static_cast<int64_t>(1)), line);
        }

        if (match(TokenType::DO)) {}
        if (check(TokenType::NEWLINE)) advance();
        auto userBody = parseBlock(false);
        skipNewlines();
        if (!match(TokenType::END)) {
            reportError("Diharapkan 'end' untuk menutup blok 'for'", peek(), "Tambahkan 'end' di akhir blok 'for'.", "Setiap blok 'for' wajib ditutup dengan kata kunci 'end' (gaya Lua).");
        }

        return std::make_unique<ForStmt>(varName, std::move(startExpr), std::move(endExpr), std::move(stepExpr), true, std::move(userBody), line);
    }

    reportError("Sintaks 'for' tidak valid. Gunakan 'for i = 1, 10 do' atau 'for x in list do'", peek());
    return nullptr;
}

std::unique_ptr<Stmt> Parser::parseRepeat() {
    Token repTok = advance();
    int line = repTok.line;

    if (check(TokenType::NEWLINE)) advance();
    auto body = std::make_unique<BlockStmt>();

    while (!isAtEnd() && !check(TokenType::UNTIL)) {
        skipNewlines();
        if (isAtEnd() || check(TokenType::UNTIL)) break;
        size_t prevCursor = cursor_;
        auto stmt = parseStatement();
        if (stmt) {
            body->statements.push_back(std::move(stmt));
        }
        if (cursor_ == prevCursor && !isAtEnd()) {
            advance();
        }
    }

    skipNewlines();
    if (!match(TokenType::UNTIL)) {
        reportError("Diharapkan 'until' untuk menutup blok 'repeat'", peek(), "Tambahkan 'until <kondisi>' di akhir blok 'repeat'.", "Setiap blok 'repeat' wajib diakhiri dengan 'until <kondisi>'.");
        return nullptr;
    }

    int untilLine = previous().line;
    auto condition = parseExpression();
    if (!condition) {
        reportError("Diharapkan ekspresi kondisi setelah 'until'", peek());
    }

    if (check(TokenType::NEWLINE)) advance();

    // Desugar repeat ... until cond into while true do body... if cond then break end end
    auto breakBlock = std::make_unique<BlockStmt>();
    breakBlock->statements.push_back(std::make_unique<BreakStmt>(untilLine));
    auto ifStmt = std::make_unique<IfStmt>(std::move(condition), std::move(breakBlock), nullptr, untilLine);
    body->statements.push_back(std::move(ifStmt));

    return std::make_unique<WhileStmt>(std::make_unique<LiteralExpr>(Value(true), line), std::move(body), line);
}

std::unique_ptr<Stmt> Parser::parseMatch() {
    Token mTok = advance();
    int line = mTok.line;
    auto subject = parseExpression();
    skipNewlines();
    std::vector<std::pair<std::vector<std::unique_ptr<Expr>>, std::unique_ptr<BlockStmt>>> cases;
    std::unique_ptr<BlockStmt> elseBranch = nullptr;

    while (!check(TokenType::END) && !isAtEnd()) {
        skipNewlines();
        if (match(TokenType::CASE)) {
            std::vector<std::unique_ptr<Expr>> vals;
            do {
                vals.push_back(parseExpression());
            } while (match(TokenType::COMMA));
            if (match(TokenType::THEN) || match(TokenType::COLON)) {}
            if (check(TokenType::NEWLINE)) advance();
            auto body = std::make_unique<BlockStmt>();
            while (!check(TokenType::CASE) && !check(TokenType::ELSE) && !check(TokenType::END) && !isAtEnd()) {
                skipNewlines();
                if (check(TokenType::CASE) || check(TokenType::ELSE) || check(TokenType::END) || isAtEnd()) break;
                auto s = parseStatement();
                if (s) body->statements.push_back(std::move(s));
            }
            cases.push_back({std::move(vals), std::move(body)});
        } else if (match(TokenType::ELSE)) {
            if (check(TokenType::NEWLINE)) advance();
            elseBranch = parseBlock(false);
            break;
        } else {
            break;
        }
    }
    skipNewlines();
    if (!match(TokenType::END)) {
        reportError("Diharapkan 'end' untuk menutup blok 'match'", peek());
    }
    return std::make_unique<MatchStmt>(std::move(subject), std::move(cases), std::move(elseBranch), line, mTok.column);
}

std::unique_ptr<Stmt> Parser::parseFnDecl() {
    Token keywordTok = advance();
    int line = keywordTok.line;
    if (!check(TokenType::IDENTIFIER)) {
        reportError("Diharapkan nama fungsi setelah '" + keywordTok.lexeme + "'", peek());
        return nullptr;
    }
    std::string name = advance().lexeme;
    std::vector<std::string> params;

    if (match(TokenType::LPAREN)) {
        skipNewlines();
        while (!check(TokenType::RPAREN) && !isAtEnd()) {
            skipNewlines();
            if (check(TokenType::RPAREN) || isAtEnd()) break;
            if (check(TokenType::IDENTIFIER)) {
                params.push_back(advance().lexeme);
            } else {
                reportError("Diharapkan nama parameter dalam deklarasi fungsi", peek());
                if (!isAtEnd() && !check(TokenType::RPAREN) && !check(TokenType::COMMA) && !check(TokenType::NEWLINE)) {
                    advance();
                }
            }
            skipNewlines();
            if (!match(TokenType::COMMA)) {
                break;
            }
            skipNewlines();
        }
        skipNewlines();
        match(TokenType::RPAREN);
    } else {
        while (check(TokenType::IDENTIFIER)) {
            params.push_back(advance().lexeme);
            match(TokenType::COMMA);
        }
    }

    functionArity_[name] = static_cast<int>(params.size());
    if (match(TokenType::DO)) {}
    bool multiLine = check(TokenType::NEWLINE);
    std::unique_ptr<BlockStmt> body = nullptr;
    if (multiLine) {
        advance();
        body = parseBlock(false);
        skipNewlines();
        if (!match(TokenType::END)) {
            reportError("Diharapkan 'end' untuk menutup fungsi '" + name + "'", peek(), "Tambahkan 'end' di akhir fungsi.", "Setiap deklarasi fungsi multi-baris wajib ditutup dengan kata kunci 'end' (gaya Lua).");
        }
    } else {
        body = std::make_unique<BlockStmt>();
        std::unique_ptr<Stmt> stmt = nullptr;
        if (check(TokenType::PRINT) || check(TokenType::SILENT_PRINT)) {
            stmt = parsePrint(check(TokenType::SILENT_PRINT));
        } else if (check(TokenType::WRITE)) {
            stmt = parseWrite();
        } else if (check(TokenType::RETURN)) {
            stmt = parseReturn();
        } else {
            auto expr = parseExpression();
            stmt = std::make_unique<ExprStmt>(std::move(expr), line);
        }
        if (stmt) body->statements.push_back(std::move(stmt));
        if (check(TokenType::END)) {
            advance();
        } else if (check(TokenType::NEWLINE) && peekNext().type == TokenType::END) {
            advance();
            advance();
        }
    }
    return std::make_unique<FnDeclStmt>(std::move(name), std::move(params), std::move(body), line);
}

std::unique_ptr<Stmt> Parser::parseReturn() {
    int line = advance().line;
    std::unique_ptr<Expr> value = nullptr;
    if (!check(TokenType::NEWLINE) && !check(TokenType::DEDENT) && !check(TokenType::END) && !isAtEnd()) {
        value = parseExpression();
    }
    if (check(TokenType::NEWLINE)) advance();
    return std::make_unique<ReturnStmt>(std::move(value), line);
}

std::unique_ptr<Stmt> Parser::parseBreak() {
    int line = advance().line;
    if (check(TokenType::NEWLINE)) advance();
    return std::make_unique<BreakStmt>(line);
}

std::unique_ptr<Stmt> Parser::parseContinue() {
    int line = advance().line;
    if (check(TokenType::NEWLINE)) advance();
    return std::make_unique<ContinueStmt>(line);
}

std::unique_ptr<IfExpr> Parser::parseIfExpr(bool isElif) {
    Token ifTok = advance();
    int ifLine = ifTok.line;
    auto condition = parseExpression();
    if (!condition) {
        reportError("Expected condition expression after '" + ifTok.lexeme + "'", peek());
    }
    if (match(TokenType::THEN)) {}
    bool multiLine = check(TokenType::NEWLINE);
    std::unique_ptr<BlockStmt> thenBranch = nullptr;
    if (multiLine) {
        advance();
        thenBranch = parseBlock(true);
    } else {
        thenBranch = std::make_unique<BlockStmt>();
        auto expr = parseExpression();
        if (expr) {
            thenBranch->statements.push_back(std::make_unique<ExprStmt>(std::move(expr), ifLine));
        }
    }
    if (check(TokenType::NEWLINE)) multiLine = true;
    skipNewlines();
    std::unique_ptr<BlockStmt> elseBranch = nullptr;
    if (check(TokenType::ELIF)) {
        auto elifExpr = parseIfExpr(true);
        elseBranch = std::make_unique<BlockStmt>();
        elseBranch->statements.push_back(std::make_unique<ExprStmt>(std::move(elifExpr), ifLine));
    } else if (match(TokenType::ELSE)) {
        if (check(TokenType::IF) || check(TokenType::ELIF)) {
            auto elifExpr = parseIfExpr(true);
            elseBranch = std::make_unique<BlockStmt>();
            elseBranch->statements.push_back(std::make_unique<ExprStmt>(std::move(elifExpr), ifLine));
        } else {
            if (check(TokenType::NEWLINE)) {
                multiLine = true;
                advance();
            }
            if (multiLine) {
                elseBranch = parseBlock(false);
            } else {
                elseBranch = std::make_unique<BlockStmt>();
                auto expr = parseExpression();
                if (expr) {
                    elseBranch->statements.push_back(std::make_unique<ExprStmt>(std::move(expr), ifLine));
                }
            }
        }
    }

    if (!isElif) {
        if (multiLine) {
            skipNewlines();
            if (!match(TokenType::END)) {
                reportError("Diharapkan 'end' untuk menutup if expression", peek(), "Tambahkan 'end' di akhir blok.", "Setiap blok 'if' multi-baris wajib ditutup dengan kata kunci 'end' (gaya Lua).");
            }
        } else {
            if (check(TokenType::END)) {
                advance();
            } else if (check(TokenType::NEWLINE) && peekNext().type == TokenType::END) {
                advance();
                advance();
            }
        }
    }
    return std::make_unique<IfExpr>(std::move(condition), std::move(thenBranch), std::move(elseBranch), ifLine);
}

std::unique_ptr<Stmt> Parser::parseAssignmentOrExpr() {
    int line = peek().line;
    if (check(TokenType::IDENTIFIER) && peekNext().type == TokenType::ASSIGN) {
        Token idTok = advance();
        std::string name = idTok.lexeme;
        int assignLine = idTok.line;
        int assignCol = idTok.column;
        advance();
        skipNewlines();
        if (check(TokenType::LOOP)) {
            int loopLine = advance().line;
            auto count = parseExpression();
            if (match(TokenType::DO)) {}
            bool multiLine = check(TokenType::NEWLINE);
            std::unique_ptr<BlockStmt> body = nullptr;
            if (multiLine) {
                advance();
                body = parseBlock(false);
                skipNewlines();
                if (!match(TokenType::END)) {
                    reportError("Diharapkan 'end' untuk menutup loop expression", peek(), "Tambahkan 'end' di akhir blok.", "Setiap blok 'loop' multi-baris wajib ditutup dengan kata kunci 'end' (gaya Lua).");
                }
            } else {
                body = std::make_unique<BlockStmt>();
                std::unique_ptr<Stmt> stmt = nullptr;
                if (check(TokenType::PRINT) || check(TokenType::SILENT_PRINT)) {
                    stmt = parsePrint(check(TokenType::SILENT_PRINT));
                } else if (check(TokenType::WRITE)) {
                    stmt = parseWrite();
                } else if (check(TokenType::RETURN)) {
                    stmt = parseReturn();
                } else {
                    auto expr = parseExpression();
                    stmt = std::make_unique<ExprStmt>(std::move(expr), loopLine);
                }
                if (stmt) body->statements.push_back(std::move(stmt));
                if (check(TokenType::END)) {
                    advance();
                } else if (check(TokenType::NEWLINE) && peekNext().type == TokenType::END) {
                    advance();
                    advance();
                }
            }
            return std::make_unique<AssignStmt>(std::move(name), std::make_unique<LoopExpr>(std::move(count), std::move(body), loopLine), line);
        }
        if (check(TokenType::IF)) {
            auto ifExpr = parseIfExpr(false);
            return std::make_unique<AssignStmt>(std::move(name), std::move(ifExpr), line);
        }
        if (check(TokenType::PRINT) || check(TokenType::SILENT_PRINT)) {
            bool silent = (peek().type == TokenType::SILENT_PRINT);
            auto printStmt = parsePrint(silent);
            if (check(TokenType::END)) advance();
            if (check(TokenType::NEWLINE)) advance();
            if (!isAtEnd() && peek().line > assignLine && peek().column > assignCol && peek().type != TokenType::END) {
                reportError("Penugasan fungsi ke variabel hanya mendukung 1 baris tanpa parameter. Gunakan 'def' untuk fungsi multi-baris.", peek(), "Gunakan 'def " + name + "()' untuk fungsi multi-baris.", "Fungsi multi-baris wajib menggunakan 'def' dan ditutup dengan 'end'.");
                while (!isAtEnd() && peek().column > assignCol) {
                    advance();
                }
                return nullptr;
            }
            auto body = std::make_unique<BlockStmt>();
            body->statements.push_back(std::move(printStmt));
            functionArity_[name] = 0;
            return std::make_unique<FnDeclStmt>(name, std::vector<std::string>{}, std::move(body), assignLine);
        }
        if (check(TokenType::WRITE)) {
            auto writeStmt = parseWrite();
            if (check(TokenType::END)) advance();
            if (check(TokenType::NEWLINE)) advance();
            if (!isAtEnd() && peek().line > assignLine && peek().column > assignCol && peek().type != TokenType::END) {
                reportError("Penugasan fungsi ke variabel hanya mendukung 1 baris tanpa parameter. Gunakan 'def' untuk fungsi multi-baris.", peek(), "Gunakan 'def " + name + "()' untuk fungsi multi-baris.", "Fungsi multi-baris wajib menggunakan 'def' dan ditutup dengan 'end'.");
                while (!isAtEnd() && peek().column > assignCol) {
                    advance();
                }
                return nullptr;
            }
            auto body = std::make_unique<BlockStmt>();
            body->statements.push_back(std::move(writeStmt));
            functionArity_[name] = 0;
            return std::make_unique<FnDeclStmt>(name, std::vector<std::string>{}, std::move(body), assignLine);
        }
        if (check(TokenType::FN)) {
            Token fnTok = advance();
            std::vector<std::string> params;
            if (match(TokenType::LPAREN)) {
                skipNewlines();
                while (!check(TokenType::RPAREN) && !isAtEnd()) {
                    skipNewlines();
                    if (check(TokenType::RPAREN) || isAtEnd()) break;
                    if (check(TokenType::IDENTIFIER)) {
                        params.push_back(advance().lexeme);
                    } else {
                        reportError("Diharapkan nama parameter dalam deklarasi fungsi", peek());
                        if (!isAtEnd() && !check(TokenType::RPAREN) && !check(TokenType::COMMA) && !check(TokenType::NEWLINE)) {
                            advance();
                        }
                    }
                    skipNewlines();
                    if (!match(TokenType::COMMA)) {
                        break;
                    }
                    skipNewlines();
                }
                skipNewlines();
                match(TokenType::RPAREN);
            } else {
                while (check(TokenType::IDENTIFIER)) {
                    params.push_back(advance().lexeme);
                    match(TokenType::COMMA);
                }
            }

            functionArity_[name] = static_cast<int>(params.size());
            if (match(TokenType::DO)) {}
            bool multiLine = check(TokenType::NEWLINE);
            std::unique_ptr<BlockStmt> body = nullptr;
            if (multiLine) {
                advance();
                body = parseBlock(false);
                skipNewlines();
                if (!match(TokenType::END)) {
                    reportError("Diharapkan 'end' untuk menutup fungsi '" + name + "'", peek(), "Tambahkan 'end' di akhir fungsi.", "Fungsi multi-baris wajib ditutup dengan kata kunci 'end' (gaya Lua).");
                }
            } else {
                body = std::make_unique<BlockStmt>();
                std::unique_ptr<Stmt> stmt = nullptr;
                if (check(TokenType::PRINT) || check(TokenType::SILENT_PRINT)) {
                    stmt = parsePrint(check(TokenType::SILENT_PRINT));
                } else if (check(TokenType::WRITE)) {
                    stmt = parseWrite();
                } else if (check(TokenType::RETURN)) {
                    stmt = parseReturn();
                } else {
                    auto expr = parseExpression();
                    stmt = std::make_unique<ExprStmt>(std::move(expr), fnTok.line);
                }
                if (stmt) body->statements.push_back(std::move(stmt));
                if (check(TokenType::END)) {
                    advance();
                } else if (check(TokenType::NEWLINE) && peekNext().type == TokenType::END) {
                    advance();
                    advance();
                }
            }
            return std::make_unique<FnDeclStmt>(name, std::move(params), std::move(body), assignLine);
        }
        auto val = parseExpression();
        if (auto* varExp = dynamic_cast<VarExpr*>(val.get())) {
            auto it = functionArity_.find(varExp->name);
            if (it != functionArity_.end()) {
                functionArity_[name] = it->second;
            }
        }
        if (check(TokenType::END)) advance();
        return std::make_unique<AssignStmt>(std::move(name), std::move(val), line);
    }

    if (check(TokenType::IDENTIFIER) && (
        peekNext().type == TokenType::PLUS_ASSIGN ||
        peekNext().type == TokenType::MINUS_ASSIGN ||
        peekNext().type == TokenType::STAR_ASSIGN ||
        peekNext().type == TokenType::SLASH_ASSIGN ||
        peekNext().type == TokenType::PERCENT_ASSIGN)) {
        Token nameTok = advance();
        Token opTok = advance();
        TokenType binOp = TokenType::PLUS;
        if (opTok.type == TokenType::MINUS_ASSIGN) binOp = TokenType::MINUS;
        else if (opTok.type == TokenType::STAR_ASSIGN) binOp = TokenType::STAR;
        else if (opTok.type == TokenType::SLASH_ASSIGN) binOp = TokenType::SLASH;
        else if (opTok.type == TokenType::PERCENT_ASSIGN) binOp = TokenType::PERCENT;
        auto rhs = parseExpression();
        if (check(TokenType::NEWLINE)) advance();
        auto combined = std::make_unique<BinaryExpr>(
            std::make_unique<VarExpr>(nameTok.lexeme, nameTok.line, nameTok.column),
            binOp, std::move(rhs), opTok.line, opTok.column);
        return std::make_unique<AssignStmt>(nameTok.lexeme, std::move(combined), line);
    }

    if (isIndexOrPropAssign()) {
        auto primary = parseCallOrPrimary();
        primary = parsePostfix(std::move(primary));
        auto makeCompound = [&](std::unique_ptr<Expr> lhs, TokenType assignOp, std::unique_ptr<Expr> rhs, int ln) -> std::unique_ptr<Expr> {
            if (assignOp == TokenType::ASSIGN) return rhs;
            TokenType binOp = TokenType::PLUS;
            if (assignOp == TokenType::MINUS_ASSIGN) binOp = TokenType::MINUS;
            else if (assignOp == TokenType::STAR_ASSIGN) binOp = TokenType::STAR;
            else if (assignOp == TokenType::SLASH_ASSIGN) binOp = TokenType::SLASH;
            else if (assignOp == TokenType::PERCENT_ASSIGN) binOp = TokenType::PERCENT;
            return std::make_unique<BinaryExpr>(std::move(lhs), binOp, std::move(rhs), ln);
        };
        if (auto* idxExpr = dynamic_cast<IndexExpr*>(primary.get())) {
            if (match(TokenType::ASSIGN) || match(TokenType::PLUS_ASSIGN) || match(TokenType::MINUS_ASSIGN) ||
                match(TokenType::STAR_ASSIGN) || match(TokenType::SLASH_ASSIGN) || match(TokenType::PERCENT_ASSIGN)) {
                TokenType op = previous().type;
                auto val = parseExpression();
                if (check(TokenType::NEWLINE)) advance();
                if (op != TokenType::ASSIGN) {
                    reportError("Compound assignment pada index belum didukung langsung, gunakan bentuk 'a[i] = a[i] + x'", previous());
                }
                return std::make_unique<IndexAssignStmt>(std::move(idxExpr->target), std::move(idxExpr->index), std::move(val), line);
            }
        }
        if (auto* getExpr = dynamic_cast<GetExpr*>(primary.get())) {
            if (match(TokenType::ASSIGN) || match(TokenType::PLUS_ASSIGN) || match(TokenType::MINUS_ASSIGN) ||
                match(TokenType::STAR_ASSIGN) || match(TokenType::SLASH_ASSIGN) || match(TokenType::PERCENT_ASSIGN)) {
                TokenType op = previous().type;
                auto val = parseExpression();
                if (check(TokenType::NEWLINE)) advance();
                (void)makeCompound;
                return std::make_unique<SetStmt>(std::move(getExpr->target), std::move(getExpr->property), std::move(val), line);
            }
        }
    }

    auto expr = parseExpression();
    if (auto* var = dynamic_cast<VarExpr*>(expr.get())) {
        auto it = functionArity_.find(var->name);
        if (it != functionArity_.end() && it->second == 0) {
            expr = std::make_unique<CallExpr>(var->name, std::vector<std::unique_ptr<Expr>>{}, var->line, var->column);
        }
    }
    if (check(TokenType::NEWLINE)) advance();
    return std::make_unique<ExprStmt>(std::move(expr), line);
}

std::unique_ptr<Expr> Parser::parseExpression() {
    auto expr = parseLogicalOr();
    if (match(TokenType::QUESTION)) {
        Token qTok = previous();
        auto thenExpr = parseExpression();
        if (!match(TokenType::COLON)) {
            reportError("Diharapkan ':' dalam ekspresi ternary '? :'", peek());
        }
        auto elseExpr = parseExpression();
        return std::make_unique<TernaryExpr>(std::move(expr), std::move(thenExpr), std::move(elseExpr), qTok.line, qTok.column);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::parseLogicalOr() {
    auto expr = parseLogicalAnd();
    while (match(TokenType::OR)) {
        Token opTok = previous();
        auto right = parseLogicalAnd();
        expr = std::make_unique<BinaryExpr>(std::move(expr), opTok.type, std::move(right), opTok.line, opTok.column);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::parseLogicalAnd() {
    auto expr = parseEquality();
    while (match(TokenType::AND)) {
        Token opTok = previous();
        auto right = parseEquality();
        expr = std::make_unique<BinaryExpr>(std::move(expr), opTok.type, std::move(right), opTok.line, opTok.column);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::parseEquality() {
    auto expr = parseRelational();
    while (match(TokenType::EQUAL_EQUAL) || match(TokenType::BANG_EQUAL)) {
        Token opTok = previous();
        auto right = parseRelational();
        expr = std::make_unique<BinaryExpr>(std::move(expr), opTok.type, std::move(right), opTok.line, opTok.column);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::parseRelational() {
    auto expr = parseRange();
    while (true) {
        if (match(TokenType::LESS) || match(TokenType::GREATER) ||
            match(TokenType::LESS_EQUAL) || match(TokenType::GREATER_EQUAL) ||
            match(TokenType::IN)) {
            Token opTok = previous();
            auto right = parseRange();
            expr = std::make_unique<BinaryExpr>(std::move(expr), opTok.type, std::move(right), opTok.line, opTok.column);
        } else if (check(TokenType::NOT) && peekNext().type == TokenType::IN) {
            Token notTok = advance();
            advance(); // consume 'in'
            auto right = parseRange();
            auto inExpr = std::make_unique<BinaryExpr>(std::move(expr), TokenType::IN, std::move(right), notTok.line, notTok.column);
            expr = std::make_unique<UnaryExpr>(TokenType::NOT, std::move(inExpr), notTok.line, notTok.column);
        } else {
            break;
        }
    }
    return expr;
}

std::unique_ptr<Expr> Parser::parseRange() {
    auto expr = parseAdditive();
    if (match(TokenType::DOT_DOT) || match(TokenType::DOT_DOT_LT)) {
        Token opTok = previous();
        auto right = parseAdditive();
        return std::make_unique<RangeExpr>(std::move(expr), std::move(right), opTok.type == TokenType::DOT_DOT, opTok.line, opTok.column);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::parseAdditive() {
    auto expr = parseMultiplicative();
    while (match(TokenType::PLUS) || match(TokenType::MINUS)) {
        Token opTok = previous();
        auto right = parseMultiplicative();
        expr = std::make_unique<BinaryExpr>(std::move(expr), opTok.type, std::move(right), opTok.line, opTok.column);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::parseMultiplicative() {
    auto expr = parseUnary();
    while (match(TokenType::STAR) || match(TokenType::SLASH) || match(TokenType::PERCENT)) {
        Token opTok = previous();
        auto right = parseUnary();
        expr = std::make_unique<BinaryExpr>(std::move(expr), opTok.type, std::move(right), opTok.line, opTok.column);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::parseUnary() {
    if (match(TokenType::MINUS) || match(TokenType::NOT) || match(TokenType::PLUS)) {
        Token opTok = previous();
        auto right = parseUnary();
        if (opTok.type == TokenType::PLUS) return right;
        return std::make_unique<UnaryExpr>(opTok.type, std::move(right), opTok.line, opTok.column);
    }
    return parsePower();
}

std::unique_ptr<Expr> Parser::parsePower() {
    auto expr = parsePostfix(parseCallOrPrimary());
    if (match(TokenType::STAR_STAR)) {
        Token opTok = previous();
        auto right = parseUnary();
        return std::make_unique<BinaryExpr>(std::move(expr), opTok.type, std::move(right), opTok.line, opTok.column);
    }
    return expr;
}

std::unique_ptr<Expr> Parser::parsePostfix(std::unique_ptr<Expr> expr) {
    while (true) {
        if (match(TokenType::LBRACKET)) {
            if (check(TokenType::COLON)) {
                advance();
                std::unique_ptr<Expr> endExpr = nullptr;
                std::unique_ptr<Expr> stepExpr = nullptr;
                if (!check(TokenType::COLON) && !check(TokenType::RBRACKET)) endExpr = parseExpression();
                if (match(TokenType::COLON)) {
                    if (!check(TokenType::RBRACKET)) stepExpr = parseExpression();
                }
                match(TokenType::RBRACKET);
                expr = std::make_unique<SliceExpr>(std::move(expr), nullptr, std::move(endExpr), std::move(stepExpr));
            } else {
                auto index = parseExpression();
                if (match(TokenType::COLON)) {
                    std::unique_ptr<Expr> endExpr = nullptr;
                    std::unique_ptr<Expr> stepExpr = nullptr;
                    if (!check(TokenType::COLON) && !check(TokenType::RBRACKET)) endExpr = parseExpression();
                    if (match(TokenType::COLON)) {
                        if (!check(TokenType::RBRACKET)) stepExpr = parseExpression();
                    }
                    match(TokenType::RBRACKET);
                    expr = std::make_unique<SliceExpr>(std::move(expr), std::move(index), std::move(endExpr), std::move(stepExpr));
                } else {
                    match(TokenType::RBRACKET);
                    expr = std::make_unique<IndexExpr>(std::move(expr), std::move(index));
                }
            }
        } else if (match(TokenType::DOT)) {
            std::string prop = advance().lexeme;
            if (match(TokenType::LPAREN)) {
                std::vector<std::unique_ptr<Expr>> args;
                if (!check(TokenType::RPAREN)) {
                    do {
                        skipNewlines();
                        if (check(TokenType::RPAREN) || isAtEnd()) break;
                        args.push_back(parseExpression());
                        skipNewlines();
                    } while (match(TokenType::COMMA));
                }
                match(TokenType::RPAREN);
                if (auto* var = dynamic_cast<VarExpr*>(expr.get())) {
                    expr = std::make_unique<CallExpr>(var->name + "." + prop, std::move(args));
                } else if (auto* get = dynamic_cast<GetExpr*>(expr.get())) {
                    if (auto* subVar = dynamic_cast<VarExpr*>(get->target.get())) {
                        if (auto* lit = dynamic_cast<LiteralExpr*>(get->property.get())) {
                            expr = std::make_unique<CallExpr>(subVar->name + "." + lit->value.toString() + "." + prop, std::move(args));
                        } else {
                            expr = std::make_unique<GetExpr>(std::move(expr), std::make_unique<LiteralExpr>(Value(prop)));
                        }
                    } else {
                        expr = std::make_unique<GetExpr>(std::move(expr), std::make_unique<LiteralExpr>(Value(prop)));
                    }
                } else {
                    expr = std::make_unique<GetExpr>(std::move(expr), std::make_unique<LiteralExpr>(Value(prop)));
                }
            } else {
                expr = std::make_unique<GetExpr>(std::move(expr), std::make_unique<LiteralExpr>(Value(prop)));
            }
        } else {
            break;
        }
    }
    return expr;
}

std::unique_ptr<Expr> Parser::parseCallOrPrimary() {
    if (match(TokenType::SILENT_PRINT)) {
        int line = previous().line;
        std::vector<std::unique_ptr<Expr>> args;
        while (!check(TokenType::NEWLINE) && !check(TokenType::DEDENT) && !check(TokenType::END) &&
               !check(TokenType::RPAREN) && !check(TokenType::RBRACKET) && !isAtEnd()) {
            match(TokenType::COMMA);
            if (check(TokenType::NEWLINE) || check(TokenType::DEDENT) || check(TokenType::END) ||
                check(TokenType::RPAREN) || check(TokenType::RBRACKET) || isAtEnd()) break;
            auto expr = parseExpression();
            if (expr) {
                args.push_back(std::move(expr));
            }
            match(TokenType::COMMA);
        }
        return std::make_unique<CallExpr>("silent_print", std::move(args), line);
    }

    if (match(TokenType::READ)) {
        auto path = parseUnary();
        return std::make_unique<ReadExpr>(std::move(path));
    }

    if (match(TokenType::NEW)) {
        std::string typeName;
        if (check(TokenType::IDENTIFIER)) {
            typeName = advance().lexeme;
        }
        return std::make_unique<NewExpr>(std::move(typeName));
    }

    if (match(TokenType::GET)) {
        auto target = parseUnary();
        std::unique_ptr<Expr> prop = nullptr;
        if (!check(TokenType::NEWLINE) && !check(TokenType::DEDENT) && !check(TokenType::END) &&
            !check(TokenType::RPAREN) && !check(TokenType::RBRACKET) && !check(TokenType::COMMA) &&
            !check(TokenType::PLUS) && !check(TokenType::MINUS) && !check(TokenType::STAR) &&
            !check(TokenType::SLASH) && !check(TokenType::PERCENT) && !check(TokenType::EQUAL_EQUAL) &&
            !check(TokenType::BANG_EQUAL) && !check(TokenType::LESS) && !check(TokenType::GREATER) &&
            !check(TokenType::LESS_EQUAL) && !check(TokenType::GREATER_EQUAL) && !check(TokenType::AND) &&
            !check(TokenType::OR) && !isAtEnd()) {
            prop = parseUnary();
        }
        return std::make_unique<GetExpr>(std::move(target), std::move(prop));
    }

    if (match(TokenType::SEND)) {
        auto target = parseUnary();
        auto data = parseUnary();
        return std::make_unique<SendExpr>(std::move(target), std::move(data));
    }

    if (check(TokenType::IDENTIFIER)) {
        Token idTok = advance();
        std::string id = idTok.lexeme;
        int line = idTok.line;
        int col = idTok.column;

        if (match(TokenType::DOT)) {
            if (!isAtEnd() && peek().type != TokenType::NEWLINE && peek().type != TokenType::DEDENT &&
                peek().type != TokenType::END && peek().type != TokenType::END_OF_FILE &&
                peek().type != TokenType::COMMA && peek().type != TokenType::RPAREN && peek().type != TokenType::RBRACKET) {
                Token propTok = advance();
                std::string fullName = id + "." + propTok.lexeme;
                while (match(TokenType::DOT)) {
                    if (!isAtEnd() && peek().type != TokenType::NEWLINE && peek().type != TokenType::DEDENT &&
                        peek().type != TokenType::END && peek().type != TokenType::END_OF_FILE &&
                        peek().type != TokenType::COMMA && peek().type != TokenType::RPAREN && peek().type != TokenType::RBRACKET) {
                        fullName += "." + advance().lexeme;
                    }
                }
                auto it = functionArity_.find(fullName);
                int arity = (it != functionArity_.end()) ? it->second : -1;

                if (fullName == "io.print") {
                    if (match(TokenType::LPAREN)) {
                        std::vector<std::unique_ptr<Expr>> args;
                        while (!check(TokenType::RPAREN) && !isAtEnd()) {
                            skipNewlines();
                            if (check(TokenType::RPAREN) || isAtEnd()) break;
                            args.push_back(parseExpression());
                            skipNewlines();
                            if (!match(TokenType::COMMA)) break;
                            skipNewlines();
                        }
                        match(TokenType::RPAREN);
                        return std::make_unique<CallExpr>(fullName, std::move(args), line, col);
                    }
                    std::vector<std::unique_ptr<Expr>> args;
                    while (!check(TokenType::NEWLINE) && !check(TokenType::DEDENT) && !check(TokenType::END) &&
                           !check(TokenType::RPAREN) && !check(TokenType::RBRACKET) && !isAtEnd()) {
                        match(TokenType::COMMA);
                        if (check(TokenType::NEWLINE) || check(TokenType::DEDENT) || check(TokenType::END) ||
                            check(TokenType::RPAREN) || check(TokenType::RBRACKET) || isAtEnd()) break;
                        auto expr = parseExpression();
                        if (expr) {
                            args.push_back(std::move(expr));
                        }
                        match(TokenType::COMMA);
                    }
                    return std::make_unique<CallExpr>(fullName, std::move(args), line, col);
                }

                if (match(TokenType::LPAREN)) {
                    std::vector<std::unique_ptr<Expr>> args;
                    while (!check(TokenType::RPAREN) && !isAtEnd()) {
                        skipNewlines();
                        if (check(TokenType::RPAREN) || isAtEnd()) break;
                        args.push_back(parseExpression());
                        skipNewlines();
                        if (!match(TokenType::COMMA)) break;
                        skipNewlines();
                    }
                    match(TokenType::RPAREN);
                    return std::make_unique<CallExpr>(fullName, std::move(args), line, col);
                }

                if (arity >= 0) {
                    if (arity > 0 && (check(TokenType::NEWLINE) || check(TokenType::COMMA) || check(TokenType::RPAREN) ||
                        check(TokenType::RBRACKET) || check(TokenType::DEDENT) || check(TokenType::END) || isAtEnd())) {
                        auto target = std::make_unique<VarExpr>(id, line, col);
                        return std::make_unique<GetExpr>(std::move(target), std::make_unique<LiteralExpr>(Value(propTok.lexeme)));
                    }
                    std::vector<std::unique_ptr<Expr>> args;
                    for (int i = 0; i < arity; ++i) {
                        if (i > 0) match(TokenType::COMMA);
                        args.push_back(parseExpression());
                    }
                    return std::make_unique<CallExpr>(fullName, std::move(args), line, col);
                }

                std::unique_ptr<Expr> target = std::make_unique<VarExpr>(id, line, col);
                target = std::make_unique<GetExpr>(std::move(target), std::make_unique<LiteralExpr>(Value(propTok.lexeme)));
                size_t dotPos = fullName.find('.', id.size() + 1);
                while (dotPos != std::string::npos) {
                    size_t nextDot = fullName.find('.', dotPos + 1);
                    std::string seg = (nextDot == std::string::npos)
                        ? fullName.substr(dotPos + 1)
                        : fullName.substr(dotPos + 1, nextDot - dotPos - 1);
                    target = std::make_unique<GetExpr>(std::move(target), std::make_unique<LiteralExpr>(Value(seg)));
                    dotPos = nextDot;
                }
                return target;
            }
        }

        auto it = functionArity_.find(id);
        if (it != functionArity_.end()) {
            int arity = it->second;
            if (check(TokenType::NEWLINE) || check(TokenType::COMMA) || check(TokenType::RPAREN) ||
                check(TokenType::RBRACKET) || check(TokenType::DEDENT) || check(TokenType::END) || isAtEnd()) {
                return std::make_unique<VarExpr>(id, line, col);
            }
            std::vector<std::unique_ptr<Expr>> args;
            if (match(TokenType::LPAREN)) {
                while (!check(TokenType::RPAREN) && !isAtEnd()) {
                    skipNewlines();
                    if (check(TokenType::RPAREN) || isAtEnd()) break;
                    args.push_back(parseExpression());
                    skipNewlines();
                    if (!match(TokenType::COMMA)) break;
                    skipNewlines();
                }
                match(TokenType::RPAREN);
            } else {
                for (int i = 0; i < arity; ++i) {
                    if (i > 0) match(TokenType::COMMA);
                    args.push_back(parseExpression());
                }
            }
            return std::make_unique<CallExpr>(id, std::move(args), line, col);
        }

        if (match(TokenType::LPAREN)) {
            std::vector<std::unique_ptr<Expr>> args;
            while (!check(TokenType::RPAREN) && !isAtEnd()) {
                skipNewlines();
                if (check(TokenType::RPAREN) || isAtEnd()) break;
                args.push_back(parseExpression());
                skipNewlines();
                if (!match(TokenType::COMMA)) break;
                skipNewlines();
            }
            match(TokenType::RPAREN);
            return std::make_unique<CallExpr>(id, std::move(args), line, col);
        }
        return std::make_unique<VarExpr>(id, line, col);
    }

    return parsePrimary();
}

std::unique_ptr<Expr> Parser::parsePrimary() {
    int line = peek().line;

    if (match(TokenType::NUMBER)) {
        const Token& tok = previous();
        if (tok.isFloat) {
            return std::make_unique<LiteralExpr>(Value(tok.floatValue), line);
        }
        return std::make_unique<LiteralExpr>(Value(tok.intValue), line);
    }

    if (match(TokenType::STRING)) {
        return parseStringInterpolation(previous());
    }

    if (match(TokenType::TRUE)) {
        return std::make_unique<LiteralExpr>(Value(true), line);
    }

    if (match(TokenType::FALSE)) {
        return std::make_unique<LiteralExpr>(Value(false), line);
    }

    if (match(TokenType::NIL)) {
        return std::make_unique<LiteralExpr>(Value(), line);
    }

    if (match(TokenType::LBRACKET)) {
        std::vector<std::unique_ptr<Expr>> elems;
        skipNewlines();
        while (!check(TokenType::RBRACKET) && !isAtEnd()) {
            skipNewlines();
            if (check(TokenType::RBRACKET) || isAtEnd()) break;
            elems.push_back(parseExpression());
            skipNewlines();
            if (!match(TokenType::COMMA)) break;
            skipNewlines();
        }
        skipNewlines();
        if (!match(TokenType::RBRACKET)) {
            reportError("Tanda kurung siku penutup ']' diharapkan", peek(), "", "Pastikan menambahkan ']' untuk menutup list.");
        }
        return std::make_unique<ListLiteralExpr>(std::move(elems), line);
    }

    if (match(TokenType::LBRACE)) {
        std::vector<std::pair<std::unique_ptr<Expr>, std::unique_ptr<Expr>>> entries;
        skipNewlines();
        while (!check(TokenType::RBRACE) && !isAtEnd()) {
            skipNewlines();
            if (check(TokenType::RBRACE) || isAtEnd()) break;
            std::unique_ptr<Expr> key;
            if (check(TokenType::IDENTIFIER) && peekNext().type == TokenType::COLON) {
                Token kTok = advance();
                key = std::make_unique<LiteralExpr>(Value(kTok.lexeme), kTok.line, kTok.column);
            } else {
                key = parseExpression();
            }
            if (!match(TokenType::COLON)) {
                reportError("Diharapkan ':' setelah key dalam map literal", peek());
            }
            auto val = parseExpression();
            entries.push_back({std::move(key), std::move(val)});
            skipNewlines();
            if (!match(TokenType::COMMA)) break;
            skipNewlines();
        }
        skipNewlines();
        if (!match(TokenType::RBRACE)) {
            reportError("Tanda kurung kurawal penutup '}' diharapkan", peek());
        }
        return std::make_unique<MapLiteralExpr>(std::move(entries), line);
    }

    if (match(TokenType::LPAREN)) {
        // Check for arrow lambda: () => expr or (a, b) => expr
        bool isLambda = false;
        size_t saveCursor = cursor_;
        std::vector<std::string> lambdaParams;
        if (check(TokenType::RPAREN)) {
            advance();
            if (check(TokenType::ARROW)) isLambda = true;
        } else if (check(TokenType::IDENTIFIER)) {
            bool allIds = true;
            while (check(TokenType::IDENTIFIER)) {
                lambdaParams.push_back(advance().lexeme);
                if (!match(TokenType::COMMA)) break;
            }
            if (allIds && match(TokenType::RPAREN) && check(TokenType::ARROW)) {
                isLambda = true;
            }
        }
        if (isLambda) {
            advance(); // consume '=>'
            auto bodyExpr = parseExpression();
            auto body = std::make_unique<BlockStmt>();
            body->statements.push_back(std::make_unique<ReturnStmt>(std::move(bodyExpr), line));
            std::string anonName = "__anon_" + std::to_string(++anonFnCounter_);
            return std::make_unique<FnExpr>(anonName, std::move(lambdaParams), std::move(body), line);
        }
        cursor_ = saveCursor;
        auto expr = parseExpression();
        if (!match(TokenType::RPAREN)) {
            reportError("Tanda kurung penutup ')' diharapkan", peek(), "", "Pastikan menambahkan ')' untuk menutup ekspresi.");
        }
        return expr;
    }

    if (match(TokenType::FN)) {
        std::vector<std::string> params;
        if (match(TokenType::LPAREN)) {
            if (!check(TokenType::RPAREN)) {
                do {
                    if (check(TokenType::IDENTIFIER)) params.push_back(advance().lexeme);
                    else break;
                } while (match(TokenType::COMMA));
            }
            match(TokenType::RPAREN);
        }
        auto body = std::make_unique<BlockStmt>();
        if (match(TokenType::ARROW)) {
            auto bodyExpr = parseExpression();
            body->statements.push_back(std::make_unique<ReturnStmt>(std::move(bodyExpr), line));
        } else {
            if (check(TokenType::NEWLINE)) advance();
            body = parseBlock(false);
            skipNewlines();
            if (!match(TokenType::END)) {
                reportError("Diharapkan 'end' untuk menutup fungsi anonim", peek());
            }
        }
        std::string anonName = "__anon_" + std::to_string(++anonFnCounter_);
        return std::make_unique<FnExpr>(anonName, std::move(params), std::move(body), line);
    }

    if (check(TokenType::IF)) {
        return parseIfExpr(false);
    }

    if (match(TokenType::IDENTIFIER)) {
        return std::make_unique<VarExpr>(previous().lexeme, line);
    }

    if (check(TokenType::PRINT) || check(TokenType::SILENT_PRINT)) {
        bool silent = (advance().type == TokenType::SILENT_PRINT);
        std::vector<std::unique_ptr<Expr>> args;
        if (match(TokenType::LPAREN)) {
            while (!check(TokenType::RPAREN) && !isAtEnd()) {
                skipNewlines();
                if (check(TokenType::RPAREN) || isAtEnd()) break;
                args.push_back(parseExpression());
                skipNewlines();
                if (!match(TokenType::COMMA)) break;
                skipNewlines();
            }
            if (!match(TokenType::RPAREN)) {
                reportError("Tanda kurung penutup ')' diharapkan", peek(), "", "Pastikan menambahkan ')' untuk menutup pemanggilan print.");
            }
        }
        return std::make_unique<CallExpr>(silent ? "silent_print" : "print", std::move(args));
    }

    if (isAtEnd()) {
        reportError("Akhir berkas tidak terduga pada evaluasi ekspresi (unexpected EOF)", peek());
    } else if (check(TokenType::NEWLINE) || check(TokenType::DEDENT) || check(TokenType::END) || check(TokenType::INDENT)) {
        advance();
        return std::make_unique<LiteralExpr>(Value(), line);
    } else {
        std::string rec = "";
        std::string sug = Diagnostic::suggestSimilar(peek().lexeme, Diagnostic::getKeywords());
        if (!sug.empty()) {
            rec = "Apakah maksud Anda '" + sug + "'?";
        }
        reportError("Token tidak terduga dalam ekspresi: '" + peek().lexeme + "'", peek(), rec);
        advance();
    }
    return std::make_unique<LiteralExpr>(Value(), line);
}

std::unique_ptr<Expr> Parser::parseStringInterpolation(const Token& strTok) {
    const std::string& text = strTok.lexeme;
    if (text.find('$') == std::string::npos && text.find('\x01') == std::string::npos) {
        return std::make_unique<LiteralExpr>(Value(text), strTok.line, strTok.column);
    }

    std::vector<std::unique_ptr<Expr>> parts;
    std::string currentLit;
    size_t i = 0;
    while (i < text.size()) {
        if (text[i] == '\x01') {
            currentLit += '$';
            i++;
        } else if (text[i] == '\\' && i + 1 < text.size() && text[i + 1] == '$') {
            currentLit += '$';
            i += 2;
        } else if (text[i] == '$' && i + 1 < text.size() && text[i + 1] == '{') {
            size_t startExpr = i + 2;
            int depth = 1;
            size_t j = startExpr;
            char inSubQuote = 0;
            while (j < text.size() && depth > 0) {
                char ch = text[j];
                if (inSubQuote != 0) {
                    if (ch == inSubQuote && (j == 0 || text[j - 1] != '\\')) inSubQuote = 0;
                } else {
                    if (ch == '"' || ch == '\'') inSubQuote = ch;
                    else if (ch == '{') depth++;
                    else if (ch == '}') depth--;
                }
                if (depth == 0) break;
                j++;
            }

            if (depth == 0) {
                if (!currentLit.empty()) {
                    parts.push_back(std::make_unique<LiteralExpr>(Value(currentLit), strTok.line, strTok.column));
                    currentLit.clear();
                }

                std::string exprStr = text.substr(startExpr, j - startExpr);
                Lexer subLexer(exprStr);
                auto subTokens = subLexer.tokenize();
                if (subLexer.hasErrors()) {
                    for (const auto& e : subLexer.getErrors()) errors_.push_back(e);
                }
                if (!subLexer.hasErrors() && !subTokens.empty()) {
                    Parser subParser(std::move(subTokens));
                    subParser.setFunctionArity(functionArity_);
                    auto parsed = subParser.parseExpression();
                    if (subParser.hasErrors()) {
                        for (const auto& e : subParser.getErrors()) errors_.push_back(e);
                    }
                    if (parsed && !subParser.hasErrors()) {
                        parts.push_back(std::move(parsed));
                    } else {
                        parts.push_back(std::make_unique<LiteralExpr>(Value("${" + exprStr + "}"), strTok.line, strTok.column));
                    }
                } else {
                    parts.push_back(std::make_unique<LiteralExpr>(Value("${" + exprStr + "}"), strTok.line, strTok.column));
                }
                i = j + 1;
            } else {
                currentLit += "${";
                i += 2;
            }
        } else if (text[i] == '$' && i + 1 < text.size() && (std::isalpha(static_cast<unsigned char>(text[i + 1])) || text[i + 1] == '_')) {
            size_t startId = i + 1;
            size_t j = startId;
            while (j < text.size() && (std::isalnum(static_cast<unsigned char>(text[j])) || text[j] == '_')) {
                j++;
            }
            if (!currentLit.empty()) {
                parts.push_back(std::make_unique<LiteralExpr>(Value(currentLit), strTok.line, strTok.column));
                currentLit.clear();
            }
            std::string varName = text.substr(startId, j - startId);
            parts.push_back(std::make_unique<VarExpr>(varName, strTok.line, strTok.column));
            i = j;
        } else {
            currentLit += text[i];
            i++;
        }
    }

    if (!currentLit.empty()) {
        parts.push_back(std::make_unique<LiteralExpr>(Value(currentLit), strTok.line, strTok.column));
    }

    if (parts.empty()) {
        return std::make_unique<LiteralExpr>(Value(""), strTok.line, strTok.column);
    }

    if (parts.size() == 1) {
        if (auto* lit = dynamic_cast<LiteralExpr*>(parts[0].get())) {
            if (lit->value.isString()) {
                return std::move(parts[0]);
            }
        }
        return std::make_unique<BinaryExpr>(
            std::make_unique<LiteralExpr>(Value(""), strTok.line, strTok.column),
            TokenType::PLUS,
            std::move(parts[0]),
            strTok.line, strTok.column
        );
    }

    std::unique_ptr<Expr> result;
    size_t startIdx = 0;

    bool firstIsString = false;
    if (auto* lit = dynamic_cast<LiteralExpr*>(parts[0].get())) {
        if (lit->value.isString()) {
            firstIsString = true;
        }
    }

    if (firstIsString) {
        result = std::move(parts[0]);
        startIdx = 1;
    } else {
        result = std::make_unique<LiteralExpr>(Value(""), strTok.line, strTok.column);
        startIdx = 0;
    }

    for (size_t k = startIdx; k < parts.size(); ++k) {
        result = std::make_unique<BinaryExpr>(
            std::move(result),
            TokenType::PLUS,
            std::move(parts[k]),
            strTok.line, strTok.column
        );
    }

    return result;
}
