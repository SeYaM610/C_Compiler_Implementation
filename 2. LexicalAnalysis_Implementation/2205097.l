%{
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <cstring>
#include "SymbolTable.h"

using namespace std;

#define STUDENT_ID "2205097"

int line_count = 1;
int error_count = 0;

ofstream token_out;
ofstream log_out;

/* Pointer for SymbolTable instance */
SymbolTable *symbolTable = nullptr;

/* Helper variables for Strings and Comments */
string str_log, str_token, cmt_log;
int str_start_line, cmt_start_line;

char getEscapeChar(char c) {
    switch (c) {
        case 'n': return '\n';
        case 't': return '\t';
        case '\\': return '\\';
        case '\'': return '\'';
        case 'a': return '\a';
        case 'f': return '\f';
        case 'r': return '\r';
        case 'b': return '\b';
        case 'v': return '\v';
        case '0': return '\0';
        default: return c;
    }
}

void insertAndLogSymbol(string name, string type) {
    if (symbolTable->insert(name, type)) {
        symbolTable->printAllScopeTable();
        log_out << "\n";
    } else {
        log_out << "\t" << name << " already exists in the current ScopeTable\n\n";
    }
}

%}

%option noyywrap

%x STRING_STATE SINGLE_LINE_COMMENT MULTI_LINE_COMMENT

DIGIT              [0-9]
LETTER             [a-zA-Z_]
ALPHANUMERIC       [a-zA-Z0-9_]
ID                 {LETTER}{ALPHANUMERIC}*
INT                {DIGIT}+
FLOAT              {DIGIT}+\.{DIGIT}+([eE][+-]?{DIGIT}+)?|{DIGIT}+[eE][+-]?{DIGIT}+|\.{DIGIT}+([eE][+-]?{DIGIT}+)?

/* Lexical Errors */
TOO_MANY_DECIMAL   {DIGIT}*\.{DIGIT}*(\.{DIGIT}*)+([eE][+-]?{DIGIT}+)?
ILL_FORMED_NUM     {DIGIT}+(\.{DIGIT}+)?[eE][+-]?{DIGIT}*\.{DIGIT}*|{DIGIT}+[eE][+-]?{DIGIT}*\.{DIGIT}*
INVALID_PREFIX_SUFFIX ({INT}|{FLOAT}){LETTER}+{ALPHANUMERIC}*

%%

"if"        { token_out << "<IF> "; log_out << "Line No. " << line_count << ": Token <IF> Lexeme " << yytext << " found.\n"; }
"else"      { token_out << "<ELSE> "; log_out << "Line No. " << line_count << ": Token <ELSE> Lexeme " << yytext << " found.\n"; }
"for"       { token_out << "<FOR> "; log_out << "Line No. " << line_count << ": Token <FOR> Lexeme " << yytext << " found.\n"; }
"while"     { token_out << "<WHILE> "; log_out << "Line No. " << line_count << ": Token <WHILE> Lexeme " << yytext << " found.\n"; }
"do"        { token_out << "<DO> "; log_out << "Line No. " << line_count << ": Token <DO> Lexeme " << yytext << " found.\n"; }
"break"     { token_out << "<BREAK> "; log_out << "Line No. " << line_count << ": Token <BREAK> Lexeme " << yytext << " found.\n"; }
"int"       { token_out << "<INT> "; log_out << "Line No. " << line_count << ": Token <INT> Lexeme " << yytext << " found.\n"; }
"char"      { token_out << "<CHAR> "; log_out << "Line No. " << line_count << ": Token <CHAR> Lexeme " << yytext << " found.\n"; }
"float"     { token_out << "<FLOAT> "; log_out << "Line No. " << line_count << ": Token <FLOAT> Lexeme " << yytext << " found.\n"; }
"double"    { token_out << "<DOUBLE> "; log_out << "Line No. " << line_count << ": Token <DOUBLE> Lexeme " << yytext << " found.\n"; }
"void"      { token_out << "<VOID> "; log_out << "Line No. " << line_count << ": Token <VOID> Lexeme " << yytext << " found.\n"; }
"return"    { token_out << "<RETURN> "; log_out << "Line No. " << line_count << ": Token <RETURN> Lexeme " << yytext << " found.\n"; }
"switch"    { token_out << "<SWITCH> "; log_out << "Line No. " << line_count << ": Token <SWITCH> Lexeme " << yytext << " found.\n"; }
"case"      { token_out << "<CASE> "; log_out << "Line No. " << line_count << ": Token <CASE> Lexeme " << yytext << " found.\n"; }
"default"   { token_out << "<DEFAULT> "; log_out << "Line No. " << line_count << ": Token <DEFAULT> Lexeme " << yytext << " found.\n"; }
"continue"  { token_out << "<CONTINUE> "; log_out << "Line No. " << line_count << ": Token <CONTINUE> Lexeme " << yytext << " found.\n"; }
"goto"      { token_out << "<GOTO> "; log_out << "Line No. " << line_count << ": Token <GOTO> Lexeme " << yytext << " found.\n"; }
"long"      { token_out << "<LONG> "; log_out << "Line No. " << line_count << ": Token <LONG> Lexeme " << yytext << " found.\n"; }
"short"     { token_out << "<SHORT> "; log_out << "Line No. " << line_count << ": Token <SHORT> Lexeme " << yytext << " found.\n"; }
"static"    { token_out << "<STATIC> "; log_out << "Line No. " << line_count << ": Token <STATIC> Lexeme " << yytext << " found.\n"; }
"unsigned"  { token_out << "<UNSIGNED> "; log_out << "Line No. " << line_count << ": Token <UNSIGNED> Lexeme " << yytext << " found.\n"; }

"+"|"-"      { token_out << "<ADDOP, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <ADDOP> Lexeme " << yytext << " found.\n"; }
"*"|"/"|"%"  { token_out << "<MULOP, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <MULOP> Lexeme " << yytext << " found.\n"; }
"++"|"--"    { token_out << "<INCOP, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <INCOP> Lexeme " << yytext << " found.\n"; }
"<"|"<="|">"|">="|"=="|"!=" { token_out << "<RELOP, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <RELOP> Lexeme " << yytext << " found.\n"; }
"="          { token_out << "<ASSIGNOP, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <ASSIGNOP> Lexeme " << yytext << " found.\n"; }
"&&"|"||"    { token_out << "<LOGICOP, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <LOGICOP> Lexeme " << yytext << " found.\n"; }
"!"          { token_out << "<NOT, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <NOT> Lexeme " << yytext << " found.\n"; }
"("          { token_out << "<LPAREN, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <LPAREN> Lexeme " << yytext << " found.\n"; }
")"          { token_out << "<RPAREN, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <RPAREN> Lexeme " << yytext << " found.\n"; }
"{"          { symbolTable->enterScope(); token_out << "<LCURL, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <LCURL> Lexeme " << yytext << " found.\n"; }
"}"          { symbolTable->exitScope(); token_out << "<RCURL, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <RCURL> Lexeme " << yytext << " found.\n"; }
"["          { token_out << "<LTHIRD, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <LTHIRD> Lexeme " << yytext << " found.\n"; }
"]"          { token_out << "<RTHIRD, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <RTHIRD> Lexeme " << yytext << " found.\n"; }
","          { token_out << "<COMMA, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <COMMA> Lexeme " << yytext << " found.\n"; }
";"          { token_out << "<SEMICOLON, " << yytext << "> "; log_out << "Line No. " << line_count << ": Token <SEMICOLON> Lexeme " << yytext << " found.\n"; }

{INT} {
    token_out << "<CONST_INT, " << yytext << "> ";
    log_out << "Line No. " << line_count << ": Token <CONST_INT> Lexeme " << yytext << " found.\n\n";
    insertAndLogSymbol(yytext, "CONST_INT");
}

{FLOAT} {
    token_out << "<CONST_FLOAT, " << yytext << "> ";
    log_out << "Line No. " << line_count << ": Token <CONST_FLOAT> Lexeme " << yytext << " found.\n\n";
    insertAndLogSymbol(yytext, "CONST_FLOAT");
}

{ID} {
    token_out << "<ID, " << yytext << "> ";
    log_out << "Line No. " << line_count << ": Token <ID> Lexeme " << yytext << " found.\n\n";
    insertAndLogSymbol(yytext, "ID");
}

'([^'\\\r\n]|\\['"ntabfrv0\\])' {
    char ch = (yytext[1] == '\\') ? getEscapeChar(yytext[2]) : yytext[1];
    token_out << "<CONST_CHAR, " << ch << "> ";
    log_out << "Line No. " << line_count << ": Token <CONST_CHAR> Lexeme " << yytext << " found.\n\n";
    string s = ""; s += ch;
    insertAndLogSymbol(s, "CONST_CHAR");
}

\" {
    BEGIN(STRING_STATE);
    str_log = "\"";
    str_token = "";
    str_start_line = line_count;
}

<STRING_STATE>\\\" {
    str_log += "\\\"";
    str_token += "\"";
}

<STRING_STATE>\\\\ {
    str_log += "\\\\";
    str_token += "\\";
}

<STRING_STATE>\\n {
    str_log += "\\n";
    str_token += "\n";
}

<STRING_STATE>\\t {
    str_log += "\\t";
    str_token += "\t";
}

<STRING_STATE>\\\r?\n {
    str_log += yytext;
    line_count++;
}

<STRING_STATE>\" {
    str_log += "\"";
    token_out << "<STRING, " << str_token << "> ";
    log_out << "Line No. " << str_start_line << ": Token <STRING> Lexeme " << str_log << " found.\n\n";
    BEGIN(INITIAL);
}

<STRING_STATE>[\r\n] {
    error_count++;
    log_out << "Error at line# " << str_start_line << ": Unfinished string " << str_log << "\n\n";
    line_count++;
    BEGIN(INITIAL);
}

<STRING_STATE><<EOF>> {
    error_count++;
    log_out << "Error at line# " << str_start_line << ": Unfinished string " << str_log << "\n\n";
    BEGIN(INITIAL);
}

<STRING_STATE>. {
    str_log += yytext[0];
    str_token += yytext[0];
}

"//" {
    BEGIN(SINGLE_LINE_COMMENT);
    cmt_log = "//";
    cmt_start_line = line_count;
}

<SINGLE_LINE_COMMENT>\\\r?\n {
    cmt_log += yytext;
    line_count++;
}

<SINGLE_LINE_COMMENT>[\r\n] {
    line_count++;
    log_out << "Line No. " << cmt_start_line << ": Token <COMMENT> Lexeme " << cmt_log << " found.\n\n";
    BEGIN(INITIAL);
}

<SINGLE_LINE_COMMENT><<EOF>> {
    log_out << "Line No. " << cmt_start_line << ": Token <COMMENT> Lexeme " << cmt_log << " found.\n\n";
    BEGIN(INITIAL);
}

<SINGLE_LINE_COMMENT>. {
    cmt_log += yytext[0];
}

"/*" {
    BEGIN(MULTI_LINE_COMMENT);
    cmt_log = "/*";
    cmt_start_line = line_count;
}

<MULTI_LINE_COMMENT>"*/" {
    cmt_log += "*/";
    log_out << "Line No. " << cmt_start_line << ": Token <COMMENT> Lexeme " << cmt_log << " found.\n\n";
    BEGIN(INITIAL);
}

<MULTI_LINE_COMMENT>\r?\n {
    cmt_log += yytext;
    line_count++;
}

<MULTI_LINE_COMMENT><<EOF>> {
    error_count++;
    log_out << "Error at line# " << cmt_start_line << ": Unfinished comment " << cmt_log << "\n\n";
    BEGIN(INITIAL);
}

<MULTI_LINE_COMMENT>. {
    cmt_log += yytext[0];
}

'' {
    error_count++;
    log_out << "Error at line# " << line_count << ": Empty character constant error " << yytext << "\n\n";
}

'([^'\\\r\n]|\\.)+' {
    error_count++;
    log_out << "Error at line# " << line_count << ": Multi character constant error " << yytext << "\n\n";
}

'([^'\\\r\n]|\\.)*[\r\n] {
    error_count++;
    log_out << "Error at line# " << line_count << ": Unfinished character " << yytext << "\n\n";
    line_count++;
}

'([^'\\\r\n]|\\.)* {
    error_count++;
    log_out << "Error at line# " << line_count << ": Unfinished character " << yytext << "\n\n";
}

{TOO_MANY_DECIMAL} {
    error_count++;
    log_out << "Error at line# " << line_count << ": Too many decimal points " << yytext << "\n\n";
}

{ILL_FORMED_NUM} {
    error_count++;
    log_out << "Error at line# " << line_count << ": Ill formed number " << yytext << "\n\n";
}

{INVALID_PREFIX_SUFFIX} {
    error_count++;
    log_out << "Error at line# " << line_count << ": Invalid Suffix on numeric constant or invalid prefix on identifier " << yytext << "\n\n";
}

[ \t\v\f\r]+ { /* Ignore whitespaces */ }
\n           { line_count++; }

. {
    error_count++;
    log_out << "Error at line# " << line_count << ": Unrecognized character " << yytext << "\n\n";
}

%%

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Please provide input file name: ./a.out <input_file>" << endl;
        return 1;
    }

    FILE *fin = fopen(argv[1], "r");
    if (!fin) {
        cout << "Cannot open input file!" << endl;
        return 1;
    }

    string token_file_name = string(STUDENT_ID) + "_token.txt";
    string log_file_name = string(STUDENT_ID) + "_log.txt";

    token_out.open(token_file_name);
    log_out.open(log_file_name);

    // Redirect std::cout to log_out so that internal prints in SymbolTable write directly to the log file
    streambuf *old_cout_buf = cout.rdbuf();
    cout.rdbuf(log_out.rdbuf());

    // Instantiate Symbol Table with bucket size 7
    symbolTable = new SymbolTable(7);

    yyin = fin;
    yylex();

    log_out << "Total lines: " << line_count << "\n";
    log_out << "Total errors: " << error_count << "\n";

    delete symbolTable;

    // Restore standard cout buffer
    cout.rdbuf(old_cout_buf);

    fclose(fin);
    token_out.close();
    log_out.close();

    return 0;
}