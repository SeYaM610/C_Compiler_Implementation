#pragma once

#include "CSubsetBaseVisitor.h"
#include <iostream>
#include <map>
#include <vector>
#include "SymbolTable.h"

using namespace std;

class CSubset : public CSubsetBaseVisitor
{
    ofstream lexLogFile;
    ofstream ErrorFile;

    map<string, string> mp;
    SymbolTable *symbolTable;

    string currentType;
    vector<string> param_types;

    int total_lines;
    int total_error;

public:
    CSubset()
    {
        symbolTable = new SymbolTable(30);
        if (!lexLogFile.is_open())
        {
            lexLogFile.open("lexLogFile.txt", ios::app);
            if (!lexLogFile)
            {
                cerr << "Error opening lexLogFile.txt" << endl;
                return;
            }
        }
        if (!ErrorFile.is_open())
        {
            ErrorFile.open("ErrorFile.txt", ios::app);
            if (!ErrorFile)
            {
                cerr << "Error opening ErrorFile.txt" << endl;
                return;
            }
        }

        currentType = "NULL";
        total_error = 0;
        total_lines = 0;
    }
    any visitStart(CSubsetParser::StartContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": start : program" << endl
                   << endl;
        // lexLogFile << ctx->getText() << endl
        //            << endl;
        symbolTable->printAllScopeTable();
        symbolTable->fullexitScope();
        lexLogFile << "Total errors: " << total_error << endl;

        return visited;
    }

    // Program
    any visitOnlyUnit(CSubsetParser::OnlyUnitContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": program : unit" << endl
                   << endl;
        lexLogFile << mp["unit"] << endl
                   << endl;
        // mp.insert({"program",mp["unit"]});
        auto it = mp.find("program");
        if (it != mp.end())
            mp["program"] = mp["unit"];
        else
            mp.insert({"program", mp["unit"]});

        return visited;
    }
    any visitProgUnit(CSubsetParser::ProgUnitContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": program : program unit" << endl
                   << endl;
        lexLogFile << mp["program"] << endl
                   << endl
                   << mp["unit"]
                   << endl
                   << endl;
        mp["program"] = mp["program"] + '\n' + mp["unit"];

        return visited;
    }

    // unit
    any visitVarDeclar(CSubsetParser::VarDeclarContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": unit : var_declaration" << endl
                   << endl;
        lexLogFile << mp["var_declaration"] << endl
                   << endl;

        // mp.insert({"unit",mp["var_declaration"]});
        auto it = mp.find("unit");
        if (it != mp.end())
            mp["unit"] = mp["var_declaration"];
        else
            mp.insert({"unit", mp["var_declaration"]});

        return visited;
    }
    any visitFuncDeclar(CSubsetParser::FuncDeclarContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": unit : func_declaration" << endl
                   << endl;
        lexLogFile << mp["func_declaration"] << endl
                   << endl;

        auto it = mp.find("unit");
        if (it != mp.end())
            mp["unit"] = mp["func_declaration"];
        else
            mp.insert({"unit", mp["func_declaration"]});

        return visited;
    }
    any visitFuncDef(CSubsetParser::FuncDefContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": unit : func_definition" << endl
                   << endl;
        lexLogFile << mp["func_definition"] << endl
                   << endl;

        auto it = mp.find("unit");
        if (it != mp.end())
            mp["unit"] = mp["func_definition"];
        else
            mp.insert({"unit", mp["func_definition"]});

        return visited;
    }

    // func_declaration
    any visitFuncDeclarParam(CSubsetParser::FuncDeclarParamContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();

        SymbolInfo *sym = symbolTable->lookUp(name);
        if (sym == nullptr)
        {
            string return_type = ctx->type_specifier()->getText();
            symbolTable->insert(name, "ID", "Func", false, return_type);
        }

        symbolTable->enterScope();
        any visited = visit(ctx->type_specifier());
        visited = visit(ctx->parameter_list());
        int paramCount = any_cast<int>(visited);
        symbolTable->exitScope();

        if (sym == nullptr)
        {
            SymbolInfo *temp = symbolTable->lookUp(name);
            reverse(param_types.begin(), param_types.end());
            temp->setParamList(param_types);
            param_types.clear();

            temp->setParamCount(paramCount);
        }
        else
        {
            lexLogFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                      << endl;
            total_error++;
        }

        lexLogFile << "Line " << line << ": func_declaration : type_specifier ID LPAREN parameter_list RPAREN SEMICOLON" << endl
                   << endl;

        string func_declaration = ctx->type_specifier()->getText() + " " + ctx->ID()->getText() + ctx->LPAREN()->getText() + mp["param_list"] + ctx->RPAREN()->getText() + ctx->SEMICOLON()->getText();
        lexLogFile << func_declaration << endl
                   << endl;

        auto it = mp.find("func_declaration");
        if (it != mp.end())
            mp["func_declaration"] = func_declaration;
        else
            mp.insert({"func_declaration", func_declaration});

        return visited;
    }
    any visitFuncDeclarNoParam(CSubsetParser::FuncDeclarNoParamContext *ctx) override
    {
        int line = ctx->getStart()->getLine();
        string name = ctx->ID()->getText();

        SymbolInfo *sym = symbolTable->lookUp(name);

        if (sym == nullptr)
        {
            string return_type = ctx->type_specifier()->getText();
            symbolTable->insert(name, "ID", "Func", false, return_type);
        }
        else
        {
            lexLogFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                      << endl;
            total_error++;
        }

        symbolTable->enterScope();
        any visited = visitChildren(ctx);
        symbolTable->exitScope();

        lexLogFile << "Line " << line << ": func_declaration : type_specifier ID LPAREN RPAREN SEMICOLON" << endl
                   << endl;

        string func_declaration = ctx->type_specifier()->getText() + " " + ctx->ID()->getText() + ctx->LPAREN()->getText() + ctx->RPAREN()->getText() + ctx->SEMICOLON()->getText();
        lexLogFile << func_declaration << endl
                   << endl;

        auto it = mp.find("func_declaration");
        if (it != mp.end())
            mp["func_declaration"] = func_declaration;
        else
            mp.insert({"func_declaration", func_declaration});

        return visited;
    }

    // func_definition
    any visitFuncDefParam(CSubsetParser::FuncDefParamContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUp(name);
        if (sym == nullptr)
        {
            string return_type = ctx->type_specifier()->getText();
            symbolTable->insert(name, "ID", "Func", false, return_type);
        }

        symbolTable->enterScope();
        any visited = visit(ctx->type_specifier());
        string type = ctx->type_specifier()->getText();

        visited = visit(ctx->parameter_list());
        int paramCount = any_cast<int>(visited);

        visited = visit(ctx->compound_statement());

        symbolTable->printAllScopeTable();
        symbolTable->exitScope();

        if (sym == nullptr)
        {
            SymbolInfo *temp = symbolTable->lookUp(name);
            reverse(param_types.begin(), param_types.end());
            temp->setParamList(param_types);
            param_types.clear();

            temp->setParamCount(paramCount);
        }
        else if (sym->getTypeName() == "Func" && sym->getReturnType() != type) // Assuming that already func with same name is Func_Declaration, not any other Func_Definition
        {
            lexLogFile << "Error at Line " << line << ": Return type mismatch with function declaration in function " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Return type mismatch with function declaration in function " << name << endl
                      << endl;
            total_error++;
        }
        else if (sym->getTypeName() == "Func" && sym->getNumOfParameters() != paramCount) // Assuming that already func with same name is Func_Declaration, not any other Func_Definition
        {
            lexLogFile << "Error at Line " << line << ": Total number of arguments mismatch with declaration in function " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Total number of arguments mismatch with declaration in function " << name << endl
                      << endl;
            total_error++;
        }
        else if (sym->getTypeName() != "Func" && name == sym->getName())
        {
            lexLogFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                      << endl;
            total_error++;
        }

        lexLogFile << "Line " << line << ": func_definition : type_specifier ID LPAREN parameter_list RPAREN compound_statement" << endl
                   << endl;

        string func_definition = ctx->type_specifier()->getText() + " " + ctx->ID()->getText() + ctx->LPAREN()->getText() + mp["param_list"] + ctx->RPAREN()->getText() + mp["compound_statement"];
        lexLogFile << func_definition << endl
                   << endl;

        auto it = mp.find("func_definition");
        if (it != mp.end())
            mp["func_definition"] = func_definition;
        else
            mp.insert({"func_definition", func_definition});

        return visited;
    }
    // Error
    any visitErrorFunc(CSubsetParser::ErrorFuncContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUp(name);
        if (sym == nullptr)
        {
            string return_type = ctx->type_specifier()->getText();
            symbolTable->insert(name, "ID", "Func", false, return_type);
        }

        symbolTable->enterScope();
        any visited = visit(ctx->type_specifier());
        string type = ctx->type_specifier()->getText();

        visited = visit(ctx->parameter_list());
        int paramCount = any_cast<int>(visited);

        lexLogFile << "Error at Line " << line << ": syntax error, unexpected token(s) '" << ctx->ADDOP()->getText() << "' before ')' " << endl
                   << endl;
        ErrorFile << "Error at Line " << line << ": syntax error, unexpected token(s) '" << ctx->ADDOP()->getText() << "' before ')' " << endl
                  << endl;
        total_error++;

        if(paramCount==0){
            lexLogFile << "Error at Line " << line << ": 1th parameter's name not given in function definition of " << name  << endl
                   << endl;
        ErrorFile << "Error at Line " << line << ": 1th parameter's name not given in function definition of " << name << endl
                  << endl;
        total_error++;
        }

        visited = visit(ctx->compound_statement());

        symbolTable->printAllScopeTable();
        symbolTable->exitScope();

        SymbolInfo *temp = symbolTable->lookUp(name);
        reverse(param_types.begin(), param_types.end());
        temp->setParamList(param_types);
        param_types.clear();
        temp->setParamCount(paramCount);

        lexLogFile << "Line " << line << ": func_definition : type_specifier ID LPAREN parameter_list RPAREN compound_statement" << endl
                   << endl;

        string func_definition = ctx->type_specifier()->getText() + " " + ctx->ID()->getText() + ctx->LPAREN()->getText() + mp["param_list"] + ctx->RPAREN()->getText() + mp["compound_statement"];
        lexLogFile << func_definition << endl
                   << endl;

        auto it = mp.find("func_definition");
        if (it != mp.end())
            mp["func_definition"] = func_definition;
        else
            mp.insert({"func_definition", func_definition});

        return visited;
    }
    any visitFuncDefNoParam(CSubsetParser::FuncDefNoParamContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUp(name);
        if (sym == nullptr)
        {
            string return_type = ctx->type_specifier()->getText();
            symbolTable->insert(name, "ID", "Func", false, return_type);
        }

        symbolTable->enterScope();
        any visited = visit(ctx->type_specifier());
        string type = ctx->type_specifier()->getText();

        visited = visit(ctx->compound_statement());

        symbolTable->printAllScopeTable();
        symbolTable->exitScope();

        if (sym == nullptr)
        {
        }
        else if (sym->getTypeName() == "Func" && sym->getReturnType() != type) // Assuming that already func with same name is Func_Declaration, not any other Func_Definition
        {
            lexLogFile << "Error at Line " << line << ": Return type mismatch with function declaration in function " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Return type mismatch with function declaration in function " << name << endl
                      << endl;
            total_error++;
        }
        else if (sym->getTypeName() == "Func" && sym->getNumOfParameters() != 0) // Assuming that already func with same name is Func_Declaration, not any other Func_Definition
        {
            lexLogFile << "Error at Line " << line << ": Total number of arguments mismatch with declaration in function " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Total number of arguments mismatch with declaration in function " << name << endl
                      << endl;
            total_error++;
        }
        else if (sym->getTypeName() != "Func" && name == sym->getName())
        {
            lexLogFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                      << endl;
            total_error++;
        }

        lexLogFile << "Line " << line << ": func_definition : type_specifier ID LPAREN RPAREN compound_statement" << endl
                   << endl;

        string func_definition = ctx->type_specifier()->getText() + " " + ctx->ID()->getText() + ctx->LPAREN()->getText() + ctx->RPAREN()->getText() + mp["compound_statement"];
        lexLogFile << func_definition << endl
                   << endl;

        auto it = mp.find("func_definition");
        if (it != mp.end())
            mp["func_definition"] = func_definition;
        else
            mp.insert({"func_definition", func_definition});

        return visited;
    }

    // parameter_list
    any visitTypeID(CSubsetParser::TypeIDContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUpLocal(name);
        string type = ctx->type_specifier()->getText();
        param_types.push_back(type);

        if (sym == nullptr)
            symbolTable->insert(name, "ID", type, false, "NULL");
        else
        {
            lexLogFile << "Error at Line " << line << ": Multiple declaration of " << name << " in parameter" << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Multiple declaration of " << name << " in parameter" << endl
                      << endl;
            total_error++;
        }

        any visited = visitChildren(ctx);

        lexLogFile << "Line " << line << ": parameter_list : type_specifier ID" << endl
                   << endl;

        string param_list = ctx->type_specifier()->getText() + " " + ctx->ID()->getText();
        lexLogFile << param_list << endl
                   << endl;

        auto it = mp.find("param_list");
        if (it != mp.end())
            mp["param_list"] = param_list;
        else
            mp.insert({"param_list", param_list});

        int size = 1;
        return size;
    }
    any visitParamListTypeID(CSubsetParser::ParamListTypeIDContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUpLocal(name);
        string type = ctx->type_specifier()->getText();
        param_types.push_back(type);

        if (sym == nullptr)
            symbolTable->insert(name, "ID", type, false, "NULL");
        else
        {
            lexLogFile << "Error at Line " << line << ": Multiple declaration of " << name << " in parameter" << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Multiple declaration of " << name << " in parameter" << endl
                      << endl;
            total_error++;
        }
        // any visited = visitChildren(ctx);
        any visited = visit(ctx->parameter_list());
        int size = any_cast<int>(visited);
        visit(ctx->type_specifier());

        lexLogFile << "Line " << line << ": parameter_list : parameter_list COMMA type_specifier ID" << endl
                   << endl;

        string param_list = mp["param_list"] + ctx->COMMA()->getText() + ctx->type_specifier()->getText() + " " + ctx->ID()->getText() + '\n';
        lexLogFile << param_list << endl;

        mp["param_list"] = param_list;

        size++;
        return size;
    }
    //Errors - 
    any visitType(CSubsetParser::TypeContext *ctx) override
    {
        int line = ctx->getStart()->getLine();
        any visited = visit(ctx->type_specifier());


        lexLogFile << "Line " << line << ": parameter_list : type_specifier" << endl
                   << endl;
        string param_list = ctx->type_specifier()->getText();
        lexLogFile << param_list << endl<<endl;

        mp["param_list"] = param_list;

        int size = 0;
        return size;
    }
    any visitParamListType(CSubsetParser::ParamListTypeContext *ctx) override
    {
        return visitChildren(ctx);
    }

    // compound_statement
    any visitComStmt(CSubsetParser::ComStmtContext *ctx) override
    {
        any visited = visitChildren(ctx);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": compound_statement : LCURL statements RCURL" << endl
                   << endl;

        string compound_statement = ctx->LCURL()->getText() + '\n' + mp["statements"] + '\n' + ctx->RCURL()->getText();
        lexLogFile << compound_statement << endl
                   << endl;

        auto it = mp.find("compound_statement");
        if (it != mp.end())
            mp["compound_statement"] = compound_statement;
        else
            mp.insert({"compound_statement", compound_statement});

        return visited;
    }
    any visitComNoStmt(CSubsetParser::ComNoStmtContext *ctx) override
    {
        any visited = visitChildren(ctx);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": compound_statement : LCURL RCURL" << endl
                   << endl;

        string compound_statement = ctx->LCURL()->getText() + '\n' + ctx->RCURL()->getText();
        lexLogFile << compound_statement << endl
                   << endl;

        auto it = mp.find("compound_statement");
        if (it != mp.end())
            mp["compound_statement"] = compound_statement;
        else
            mp.insert({"compound_statement", compound_statement});

        return visited;
    }

    // var_declaration
    any visitVar_declaration(CSubsetParser::Var_declarationContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        any visited = visit(ctx->type_specifier());
        visit(ctx->declaration_list());

        int line = ctx->getStart()->getLine();

        if (ctx->type_specifier()->getText() == "void")
        {
            lexLogFile << "Error at Line " << line << ": Variable type cannot be void " << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Variable type cannot be void " << endl
                      << endl;
            total_error++;
        }

        lexLogFile << "Line " << line << ": var_declaration : type_specifier declaration_list SEMICOLON" << endl
                   << endl;

        string var_declaration = ctx->type_specifier()->getText() + " " + mp["declaration_list"] + ctx->SEMICOLON()->getText();
        lexLogFile << var_declaration << endl
                   << endl;

        auto it = mp.find("var_declaration");
        if (it != mp.end())
            mp["var_declaration"] = var_declaration;
        else
            mp.insert({"var_declaration", var_declaration});

        return visited;
    }

    // type_specifier
    any visitTypeInt(CSubsetParser::TypeIntContext *ctx) override
    {
        currentType = "int"; // Setting the current data type

        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": type_specifier : INT" << endl
                   << endl;
        lexLogFile << ctx->getText() << endl
                   << endl;

        return visited;
    }
    any visitTypeFloat(CSubsetParser::TypeFloatContext *ctx) override
    {
        currentType = "float"; // Setting the current data type

        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": type_specifier : FLOAT" << endl
                   << endl;
        lexLogFile << ctx->getText() << endl
                   << endl;

        return visited;
    }
    any visitTypeVoid(CSubsetParser::TypeVoidContext *ctx) override
    {
        currentType = "void"; // Setting the current data type

        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": type_specifier : VOID" << endl
                   << endl;
        lexLogFile << ctx->getText() << endl
                   << endl;

        return visited;
    }

    // declaration_list
    any visitId(CSubsetParser::IdContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUpLocal(name);

        if (sym == nullptr)
            symbolTable->insert(name, "ID", currentType, false, "NULL");
        else
        {
            lexLogFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                      << endl;
            total_error++;
        }

        any visited = visitChildren(ctx);

        string declaration_list = ctx->getText();
        auto it = mp.find("declaration_list");
        if (it != mp.end())
            mp["declaration_list"] = declaration_list;
        else
            mp.insert({"declaration_list", declaration_list});

        lexLogFile << "Line " << line << ": declaration_list : ID" << endl
                   << endl;
        lexLogFile << declaration_list << endl
                   << endl;
        return name;
    }
    any visitIdArray(CSubsetParser::IdArrayContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUpLocal(name);

        if (sym == nullptr)
            symbolTable->insert(name, "ID", currentType, true, "NULL");
        else
        {
            lexLogFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                      << endl;
            total_error++;
        }

        any visited = visitChildren(ctx);

        string declaration_list = ctx->getText();
        auto it = mp.find("declaration_list");
        if (it != mp.end())
            mp["declaration_list"] = declaration_list;
        else
            mp.insert({"declaration_list", declaration_list});

        lexLogFile << "Line " << line << ": declaration_list : ID LTHIRD CONST_INT RTHIRD" << endl
                   << endl;
        lexLogFile << declaration_list << endl
                   << endl;
        return visited;
    }
    any visitListCommaId(CSubsetParser::ListCommaIdContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUpLocal(name);

        if (sym == nullptr)
            symbolTable->insert(name, "ID", currentType, false, "NULL");
        else
        {
            lexLogFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                      << endl;
            total_error++;
        }

        any visited = visitChildren(ctx);

        string declaration_list = mp["declaration_list"] + ctx->COMMA()->getText() + ctx->ID()->getText();
        auto it = mp.find("declaration_list");
        if (it != mp.end())
            mp["declaration_list"] = declaration_list;
        else
            mp.insert({"declaration_list", declaration_list});

        lexLogFile << "Line " << line << ": declaration_list : declaration_list COMMA ID" << endl
                   << endl;
        lexLogFile << declaration_list << endl
                   << endl;
        return visited;
    }
    any visitListArray(CSubsetParser::ListArrayContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUpLocal(name);

        if (sym == nullptr)
            symbolTable->insert(name, "ID", currentType, true, "NULL");
        else
        {
            lexLogFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                      << endl;
            total_error++;
        }

        any visited = visitChildren(ctx);

        string declaration_list = ctx->getText();
        auto it = mp.find("declaration_list");
        if (it != mp.end())
            mp["declaration_list"] = declaration_list;
        else
            mp.insert({"declaration_list", declaration_list});

        lexLogFile << "Line " << line << ": declaration_list : declaration_list COMMA ID LTHIRD CONST_INT RTHIRD" << endl
                   << endl;
        lexLogFile << declaration_list << endl
                   << endl;

        return visited;
    }
    any visitIdError(CSubsetParser::IdErrorContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()[0]->getText();
        SymbolInfo *sym = symbolTable->lookUpLocal(name);

        if (sym == nullptr)
            symbolTable->insert(name, "ID", currentType, false, "NULL");
        else
        {
            lexLogFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Multiple declaration of " << name << endl
                      << endl;
            total_error++;
        }
        any visited = visitChildren(ctx);

        string declaration_list = name;
        lexLogFile << "Line " << line << ": declaration_list : ID" << endl
                   << endl;
        lexLogFile << declaration_list << endl
                   << endl;

        lexLogFile << "Error at Line " << line << ": syntax error, unexpected token(s) '-" << ctx->ID()[1]->getText() << "' in declaration list " << endl
                   << endl;
        ErrorFile << "Error at Line " << line << ": syntax error, unexpected token(s) '-" << ctx->ID()[1]->getText() << "' in declaration list " << endl
                  << endl;
        total_error++;

        auto it = mp.find("declaration_list");
        if (it != mp.end())
            mp["declaration_list"] = declaration_list;
        else
            mp.insert({"declaration_list", declaration_list});

        return name;
    }

    // statements
    any visitStmtOnly(CSubsetParser::StmtOnlyContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": statements : statement" << endl
                   << endl;

        string statements = mp["statement"];
        lexLogFile << statements << endl
                   << endl;

        auto it = mp.find("statements");
        if (it != mp.end())
            mp["statements"] = statements;
        else
            mp.insert({"statements", statements});

        return visited;
    }
    any visitStmt_stmt(CSubsetParser::Stmt_stmtContext *ctx) override
    {
        any visited = visit(ctx->statements());

        string statements = mp["statements"];
        visited = visit(ctx->statement());
        statements += '\n' + mp["statement"];

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": statements : statements statement" << endl
                   << endl;
        lexLogFile << statements << endl
                   << endl;

        auto it = mp.find("statements");
        if (it != mp.end())
            mp["statements"] = statements;
        else
            mp.insert({"statements", statements});

        return visited;
    }

    // statement
    any visitStmtVar(CSubsetParser::StmtVarContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": statement : var_declaration" << endl
                   << endl;

        string statement = mp["var_declaration"];
        lexLogFile << statement << endl
                   << endl;

        auto it = mp.find("statement");
        if (it != mp.end())
            mp["statement"] = statement;
        else
            mp.insert({"statement", statement});

        return visited;
    }
    any visitStmtExpr(CSubsetParser::StmtExprContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": statement : expression_statement" << endl
                   << endl;

        string statement = mp["expression_statement"];
        lexLogFile << statement << endl
                   << endl;

        auto it = mp.find("statement");
        if (it != mp.end())
            mp["statement"] = statement;
        else
            mp.insert({"statement", statement});

        return visited;
    }

    any visitStmtComExpr(CSubsetParser::StmtComExprContext *ctx) override
    {
        symbolTable->enterScope();
        any visited = visitChildren(ctx);
        symbolTable->printAllScopeTable();
        symbolTable->exitScope();

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": statement : compound_statement" << endl
                   << endl;

        string statement = mp["compound_statement"];
        lexLogFile << statement << endl
                   << endl;

        auto it = mp.find("statement");
        if (it != mp.end())
            mp["statement"] = statement;
        else
            mp.insert({"statement", statement});

        return visited;
    }

    any visitStmtFOR(CSubsetParser::StmtFORContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": statement : FOR LPAREN expression_statement expression_statement expression RPAREN statement" << endl
                   << endl;

        string statement = ctx->FOR()->getText() + ctx->LPAREN()->getText() + ctx->expression_statement()[0]->getText() + ctx->expression_statement()[1]->getText() + ctx->expression()->getText() + ctx->RPAREN()->getText() + mp["statement"];
        lexLogFile << statement << endl
                   << endl;

        auto it = mp.find("statement");
        if (it != mp.end())
            mp["statement"] = statement;
        else
            mp.insert({"statement", statement});

        return visited;
    }

    any visitStmtIF(CSubsetParser::StmtIFContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": statement : IF LPAREN expression RPAREN statement" << endl
                   << endl;

        string statement = ctx->IF()->getText() + " " + ctx->LPAREN()->getText() + ctx->expression()->getText() + ctx->RPAREN()->getText() + mp["statement"];
        lexLogFile << statement << endl
                   << endl;

        auto it = mp.find("statement");
        if (it != mp.end())
            mp["statement"] = statement;
        else
            mp.insert({"statement", statement});

        return visited;
    }

    any visitStmtIfElse(CSubsetParser::StmtIfElseContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": statement : IF LPAREN expression RPAREN statement ELSE statement" << endl
                   << endl;

        string statement = ctx->IF()->getText() + " " + ctx->LPAREN()->getText() + ctx->expression()->getText() + ctx->RPAREN()->getText() + ctx->statement()[0]->getText() + '\n' + ctx->ELSE()->getText() + '\n' + ctx->statement()[1]->getText();
        lexLogFile << statement << endl
                   << endl;

        auto it = mp.find("statement");
        if (it != mp.end())
            mp["statement"] = statement;
        else
            mp.insert({"statement", statement});

        return visited;
    }

    any visitStmtWhile(CSubsetParser::StmtWhileContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": statement : WHILE LPAREN expression RPAREN statement" << endl
                   << endl;

        string statement = ctx->WHILE()->getText() + ctx->LPAREN()->getText() + ctx->expression()->getText() + ctx->RPAREN()->getText() + mp["statement"];
        lexLogFile << statement << endl
                   << endl;

        auto it = mp.find("statement");
        if (it != mp.end())
            mp["statement"] = statement;
        else
            mp.insert({"statement", statement});

        return visited;
    }

    any visitStmtPrint(CSubsetParser::StmtPrintContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUp(name);
        if (sym == nullptr)
        {
            lexLogFile << "Error at Line " << line << ": Undeclared variable " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Undeclared variable " << name << endl
                      << endl;
            total_error++;
        }

        lexLogFile << "Line " << line << ": statement : PRINTLN LPAREN ID RPAREN SEMICOLON" << endl
                   << endl;

        string statement = ctx->PRINTLN()->getText() + ctx->LPAREN()->getText() + ctx->ID()->getText() + ctx->RPAREN()->getText() + ctx->SEMICOLON()->getText();
        lexLogFile << statement << endl
                   << endl;

        auto it = mp.find("statement");
        if (it != mp.end())
            mp["statement"] = statement;
        else
            mp.insert({"statement", statement});

        return visited;
    }

    any visitStmtReturn(CSubsetParser::StmtReturnContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": statement : RETURN expression SEMICOLON" << endl
                   << endl;

        string statement = ctx->RETURN()->getText() + " " + ctx->expression()->getText() + ctx->SEMICOLON()->getText();
        lexLogFile << statement << endl
                   << endl;

        auto it = mp.find("statement");
        if (it != mp.end())
            mp["statement"] = statement;
        else
            mp.insert({"statement", statement});

        return visited;
    }

    // expression_statement
    any visitExprStmtSemi(CSubsetParser::ExprStmtSemiContext *ctx) override
    {
        return visitChildren(ctx);
    }

    any visitExprStmtExprSemi(CSubsetParser::ExprStmtExprSemiContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": expression_statement : expression SEMICOLON" << endl
                   << endl;

        string expression_statement = mp["expression"] + ctx->SEMICOLON()->getText();
        lexLogFile << expression_statement << endl
                   << endl;

        auto it = mp.find("expression_statement");
        if (it != mp.end())
            mp["expression_statement"] = expression_statement;
        else
            mp.insert({"expression_statement", expression_statement});

        return visited;
    }
    any visitErrorNoSemiColon(CSubsetParser::ErrorNoSemiColonContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Error at Line " << line << ": syntax error, missing ';' after expression '" << mp["expression"] << "'" << endl
                   << endl;
        ErrorFile << "Error at Line " << line << ": syntax error, missing ';' after expression '" << mp["expression"] << "'" << endl
                  << endl;
        total_error++;

        lexLogFile << "Line " << line << ": expression_statement : expression (missing SEMICOLON)" << endl
                   << endl;

        string expression_statement = mp["expression"];
        lexLogFile << expression_statement << endl
                   << endl;

        auto it = mp.find("expression_statement");
        if (it != mp.end())
            mp["expression_statement"] = expression_statement;
        else
            mp.insert({"expression_statement", expression_statement});

        return visited;
    }

    // variable
    any visitVarOnlyID(CSubsetParser::VarOnlyIDContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();
        string variable = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUp(variable);

        string type = "NULL";
        if (sym != nullptr)
            type = sym->getTypeName();

        if (sym == nullptr)
        {
            lexLogFile << "Error at Line " << line << ": Undeclared variable " << variable << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Undeclared variable " << variable << endl
                      << endl;
            total_error++;
        }
        else if (sym->getIfArray())
        {
            lexLogFile << "Error at Line " << line << ": Type mismatch, " << variable << " is an array" << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Type mismatch, " << variable << " is an array" << endl
                      << endl;
            total_error++;
            type = "Error";
        }

        lexLogFile << "Line " << line << ": variable : ID" << endl
                   << endl;

        lexLogFile << variable << endl
                   << endl;

        auto it = mp.find("variable");
        if (it != mp.end())
            mp["variable"] = variable;
        else
            mp.insert({"variable", variable});

        return type;
    }
    any visitVarIdLR_Third(CSubsetParser::VarIdLR_ThirdContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUp(name);

        any visited = visit(ctx->expression());
        string type = any_cast<string>(visited);
        // cout<<name<< " "<<type<<endl;

        if (sym == nullptr)
        {
            lexLogFile << "Error at Line " << line << ": Undeclared variable " << name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Undeclared variable " << name << endl
                      << endl;
            total_error++;
        }
        else if (!sym->getIfArray())
        {
            lexLogFile << "Error at Line " << line << ": " << name << " not an array" << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": " << name << " not an array" << endl
                      << endl;
            total_error++;
        }
        else if (type == "float")
        {
            lexLogFile << "Error at Line " << line << ": Expression inside third brackets not an integer" << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Expression inside third brackets not an integer" << endl
                      << endl;
            total_error++;
        }

        lexLogFile << "Line " << line << ": variable : ID LTHIRD expression RTHIRD" << endl
                   << endl;

        string variable = ctx->ID()->getText() + ctx->LTHIRD()->getText() + ctx->expression()->getText() + ctx->RTHIRD()->getText();
        lexLogFile << variable << endl
                   << endl;

        auto it = mp.find("variable");
        if (it != mp.end())
            mp["variable"] = variable;
        else
            mp.insert({"variable", variable});

        string typee = "NULL";
        if (sym != nullptr)
            typee = sym->getTypeName();
        return typee;
    }

    // expression
    any visitExprLogic(CSubsetParser::ExprLogicContext *ctx) override
    {
        any visited = visit(ctx->logic_expression());
        string type = any_cast<string>(visited);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": expression : logic_expression" << endl
                   << endl;

        string expression = ctx->logic_expression()->getText();
        lexLogFile << expression << endl
                   << endl;

        auto it = mp.find("expression");
        if (it != mp.end())
            mp["expression"] = expression;
        else
            mp.insert({"expression", expression});

        return type;
    }

    any visitExprVarLogic(CSubsetParser::ExprVarLogicContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        any visited = visit(ctx->variable());
        string var_type = any_cast<string>(visited);

        // SymbolInfo *sym = symbolTable->lookUp(name);
        // string var_type;
        // if (sym != nullptr)
        //     var_type = sym->getTypeName();
        // else
        //     var_type = "NULL";
        // lexLogFile << "Variable type : " << var_type << endl;

        visited = visit(ctx->logic_expression());
        string value_type = any_cast<string>(visited);
        // lexLogFile << "Value type : " << value_type << endl;

        int line = ctx->getStart()->getLine();

        if (value_type == "voidFunc")
        {
            lexLogFile << "Error at Line " << line << ": Void function used in expression" << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Void function used in expression" << endl
                      << endl;
            total_error++;
        }
        else if (var_type != value_type && var_type != "NULL" && var_type != "Error" && value_type != "NULL" && value_type != "Zero" && !(var_type == "float" && value_type == "int"))
        {
            lexLogFile << "Error at Line " << line << ": Type Mismatch" << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Type Mismatch" << endl
                      << endl;
            total_error++;
        }

        lexLogFile << "Line " << line << ": expression : variable ASSIGNOP logic_expression" << endl
                   << endl;

        string expression = ctx->variable()->getText() + ctx->ASSIGNOP()->getText() + mp["logic_expression"];
        lexLogFile << expression << endl
                   << endl;

        // lexLogFile << ctx->variable()->toString();

        auto it = mp.find("expression");
        if (it != mp.end())
            mp["expression"] = expression;
        else
            mp.insert({"expression", expression});

        return visited;
    }

    // logic_expression
    any visitLogicRel(CSubsetParser::LogicRelContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        any visited = visit(ctx->rel_expression());
        string type = any_cast<string>(visited);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": logic_expression : rel_expression" << endl
                   << endl;

        string logic_expression = mp["rel_expression"];
        lexLogFile << logic_expression << endl
                   << endl;

        auto it = mp.find("logic_expression");
        if (it != mp.end())
            mp["logic_expression"] = logic_expression;
        else
            mp.insert({"logic_expression", logic_expression});

        return type;
    }

    // any visitLogicRelLOGICOP(CSubsetParser::LogicRelLOGICOPContext *ctx) override
    // {
    //     any visited = visitChildren(ctx);
    //     int line = ctx->getStart()->getLine();

    //     lexLogFile << "Line " << line << ": logic_expression : rel_expression LOGICOP rel_expression" << endl
    //                << endl;

    //     string logic_expression = ctx->rel_expression()->getText() ;
    //     lexLogFile << logic_expression << endl
    //                << endl;

    //     auto it = mp.find("logic_expression");
    //     if (it != mp.end())
    //         mp["logic_expression"] = logic_expression;
    //     else
    //         mp.insert({"logic_expression", logic_expression});

    //     return visited;
    // }

    // rel_expression
    any visitRelExprSim(CSubsetParser::RelExprSimContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        any visited = visit(ctx->simple_expression());
        string type = any_cast<string>(visited);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": rel_expression : simple_expression" << endl
                   << endl;

        string rel_expression = mp["simple_expression"];
        lexLogFile << rel_expression << endl
                   << endl;

        auto it = mp.find("rel_expression");
        if (it != mp.end())
            mp["rel_expression"] = rel_expression;
        else
            mp.insert({"rel_expression", rel_expression});

        return type;
    }

    any visitRelExprSimRELOP(CSubsetParser::RelExprSimRELOPContext *ctx) override
    {
        any visited = visit(ctx->simple_expression()[0]);
        string type = any_cast<string>(visited);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": rel_expression : simple_expression RELOP simple_expression" << endl
                   << endl;

        string rel_expression = ctx->simple_expression()[0]->getText() + ctx->RELOP()->getText() + ctx->simple_expression()[1]->getText();
        lexLogFile << rel_expression << endl
                   << endl;

        auto it = mp.find("rel_expression");
        if (it != mp.end())
            mp["rel_expression"] = rel_expression;
        else
            mp.insert({"rel_expression", rel_expression});

        return type;
    }

    // simple_expression
    any visitSimExpTerm(CSubsetParser::SimExpTermContext *ctx) override
    {
        any visited = visit(ctx->term());
        string type = any_cast<string>(visited);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": simple_expression : term" << endl
                   << endl;

        string simple_expression = ctx->term()->getText();
        lexLogFile << simple_expression << endl
                   << endl;

        auto it = mp.find("simple_expression");
        if (it != mp.end())
            mp["simple_expression"] = simple_expression;
        else
            mp.insert({"simple_expression", simple_expression});

        return type;
    }

    any visitSimExpADDOPTerm(CSubsetParser::SimExpADDOPTermContext *ctx) override
    {
        any visited = visit(ctx->simple_expression());
        string SimExpr_type = any_cast<string>(visited);

        visited = visit(ctx->term());
        string Term_type = any_cast<string>(visited);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": simple_expression : simple_expression ADDOP term" << endl
                   << endl;

        string simple_expression = ctx->simple_expression()->getText() + ctx->ADDOP()->getText() + ctx->term()->getText();
        lexLogFile << simple_expression << endl
                   << endl;

        auto it = mp.find("simple_expression");
        if (it != mp.end())
            mp["simple_expression"] = simple_expression;
        else
            mp.insert({"simple_expression", simple_expression});

        string type;
        if (SimExpr_type == "float" && Term_type == "float")
            type = "float";
        else
            type = "int";
        return type;
    }
    any visitErrorAssign(CSubsetParser::ErrorAssignContext *ctx) override
    {
        any visited = visit(ctx->simple_expression());
        string SimExpr_type = any_cast<string>(visited);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Error at Line " << line << ": syntax error, invalid operand '=' after '" << ctx->ADDOP()->getText() << "'" << endl
                   << endl;
        ErrorFile << "Error at Line " << line << ": syntax error, invalid operand '=' after '" << ctx->ADDOP()->getText() << "'" << endl
                  << endl;
        total_error++;

        string simple_expression = ctx->simple_expression()->getText();

        auto it = mp.find("simple_expression");
        if (it != mp.end())
            mp["simple_expression"] = simple_expression;
        else
            mp.insert({"simple_expression", simple_expression});

        return SimExpr_type;
    }

    // term
    any visitTermUnary(CSubsetParser::TermUnaryContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        any visited = visit(ctx->unary_expression());
        string type = any_cast<string>(visited);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": term : unary_expression" << endl
                   << endl;

        string term = ctx->unary_expression()->getText();
        lexLogFile << term << endl
                   << endl;

        auto it = mp.find("term");
        if (it != mp.end())
            mp["term"] = term;
        else
            mp.insert({"term", term});

        return type;
    }

    any visitTermMulUnary(CSubsetParser::TermMulUnaryContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        any visited = visit(ctx->term());
        string term_type = any_cast<string>(visited);
        visited = visit(ctx->unary_expression());
        string unary_type = any_cast<string>(visited);
        // lexLogFile <<term_type << " "<<unary_type<<endl;

        if (unary_type == "voidFunc")
        {
            lexLogFile << "Error at Line " << line << ": Void function used in expression" << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Void function used in expression" << endl
                      << endl;
            total_error++;
        }
        else if ((term_type == "float" || unary_type == "float") && ctx->MULOP()->getText() == "%")
        {
            lexLogFile << "Error at Line " << line << ": Non-Integer operand on modulus operator" << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Non-Integer operand on modulus operator" << endl
                      << endl;
            total_error++;
        }
        else if (unary_type == "Zero" && ctx->MULOP()->getText() == "%")
        {
            lexLogFile << "Error at Line " << line << ": Modulus by Zero" << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Modulus by Zero" << endl
                      << endl;
            total_error++;
        }

        lexLogFile << "Line " << line << ": term : term MULOP unary_expression" << endl
                   << endl;

        string term = ctx->term()->getText() + ctx->MULOP()->getText() + ctx->unary_expression()->getText();
        lexLogFile << term << endl
                   << endl;

        auto it = mp.find("term");
        if (it != mp.end())
            mp["term"] = term;
        else
            mp.insert({"term", term});

        string type;
        if (term_type == "float" && unary_type == "float")
            type = "float";
        else if (term_type == "float" && unary_type == "Zero")
            type = "float";
        else
            type = "int";
        return type;
    }

    // unary_expression
    any visitUnaryADDOP(CSubsetParser::UnaryADDOPContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": unary_expression : ADDOP unary_expression" << endl
                   << endl;

        string unary_expression = ctx->ADDOP()->getText() + ctx->unary_expression()->getText();
        lexLogFile << unary_expression << endl
                   << endl;

        auto it = mp.find("unary_expression");
        if (it != mp.end())
            mp["unary_expression"] = unary_expression;
        else
            mp.insert({"unary_expression", unary_expression});

        return visited;
    }
    any visitUnaryNOT(CSubsetParser::UnaryNOTContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": unary_expression : NOT unary_expression" << endl
                   << endl;

        string unary_expression = ctx->NOT()->getText() + ctx->unary_expression()->getText();
        lexLogFile << unary_expression << endl
                   << endl;

        auto it = mp.find("unary_expression");
        if (it != mp.end())
            mp["unary_expression"] = unary_expression;
        else
            mp.insert({"unary_expression", unary_expression});

        return visited;
    }
    any visitUnaryFac(CSubsetParser::UnaryFacContext *ctx) override
    {
        //  any visited = visitChildren(ctx);
        any visited = visit(ctx->factor());
        string type = any_cast<string>(visited);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": unary_expression : factor" << endl
                   << endl;

        string unary_expression = ctx->factor()->getText();
        lexLogFile << unary_expression << endl
                   << endl;

        auto it = mp.find("unary_expression");
        if (it != mp.end())
            mp["unary_expression"] = unary_expression;
        else
            mp.insert({"unary_expression", unary_expression});

        return type;
    }

    // factor
    any visitFacVar(CSubsetParser::FacVarContext *ctx) override
    {
        any visited = visit(ctx->variable());
        string type = any_cast<string>(visited);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": factor : variable" << endl
                   << endl;

        string factor = ctx->variable()->getText();
        lexLogFile << factor << endl
                   << endl;

        auto it = mp.find("factor");
        if (it != mp.end())
            mp["factor"] = factor;
        else
            mp.insert({"factor", factor});

        return type;
    }

    any visitFacIdLR_Paren(CSubsetParser::FacIdLR_ParenContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        any visited = visit(ctx->argument_list());
        int NumOfArgu = any_cast<int>(visited);

        string func_name = ctx->ID()->getText();
        SymbolInfo *sym = symbolTable->lookUp(func_name);

        if (sym == nullptr)
        {
            lexLogFile << "Error at Line " << line << ": Undeclared function " << func_name << endl
                       << endl;
            ErrorFile << "Error at Line " << line << ": Undeclared function " << func_name << endl
                      << endl;
            total_error++;
        }

        else if (sym->getTypeName() == "Func")
        {
            if (sym->getNumOfParameters() != NumOfArgu)
            {
                lexLogFile << "Error at Line " << line << ": Total number of arguments mismatch in function " << func_name << endl
                           << endl;
                ErrorFile << "Error at Line " << line << ": Total number of arguments mismatch in function " << func_name << endl
                          << endl;
                total_error++;
            }
            else
            {
                // cout<<"FUNC "<<func_name<<endl;
                vector<string> funcParamList = sym->getParamList();
                for (int i = 0; i < NumOfArgu; i++)
                {
                    // cout<<param_types[i]<<" "<<funcParamList[i]<<endl;
                    if (param_types[i] != funcParamList[i] && param_types[i] != "Error")
                    {
                        lexLogFile << "Error at Line " << line << ": " << i + 1 << "th argument mismatch in function " << func_name << endl
                                   << endl;
                        ErrorFile << "Error at Line " << line << ": " << i + 1 << "th argument mismatch in function " << func_name << endl
                                  << endl;
                        total_error++;
                        break;
                    }
                }
            }
        }
        param_types.clear();

        lexLogFile << "Line " << line << ": factor : ID LPAREN argument_list RPAREN" << endl
                   << endl;

        string factor = ctx->ID()->getText() + ctx->LPAREN()->getText() + ctx->argument_list()->getText() + ctx->RPAREN()->getText();
        lexLogFile << factor << endl
                   << endl;

        auto it = mp.find("factor");
        if (it != mp.end())
            mp["factor"] = factor;
        else
            mp.insert({"factor", factor});

        string type;
        if (sym == nullptr)
            type = "NULL";
        else if (sym->getTypeName() == "Func" && sym->getReturnType() == "void")
            type = "voidFunc";
        else if (sym->getTypeName() == "Func")
            type = sym->getReturnType();
        else
            type = sym->getTypeName();
        return type;
    }

    any visitFacLR_Paren(CSubsetParser::FacLR_ParenContext *ctx) override
    {
        any visited = visit(ctx->expression());
        string type = any_cast<string>(visited);

        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": factor : LPAREN expression RPAREN" << endl
                   << endl;

        string factor = ctx->LPAREN()->getText() + ctx->expression()->getText() + ctx->RPAREN()->getText();
        lexLogFile << factor << endl
                   << endl;

        auto it = mp.find("factor");
        if (it != mp.end())
            mp["factor"] = factor;
        else
            mp.insert({"factor", factor});

        return type;
    }
    any visitFacINT(CSubsetParser::FacINTContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": factor : CONST_INT" << endl
                   << endl;

        string factor = ctx->CONST_INT()->getText();
        lexLogFile << factor << endl
                   << endl;

        auto it = mp.find("factor");
        if (it != mp.end())
            mp["factor"] = factor;
        else
            mp.insert({"factor", factor});

        string type = "int";
        if (factor == "0")
            type = "Zero";
        return type;
    }
    any visitFacFLOAT(CSubsetParser::FacFLOATContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": factor : CONST_FLOAT" << endl
                   << endl;

        string factor = ctx->CONST_FLOAT()->getText();
        lexLogFile << factor << endl
                   << endl;

        auto it = mp.find("factor");
        if (it != mp.end())
            mp["factor"] = factor;
        else
            mp.insert({"factor", factor});

        string type = "float";
        return type;
    }

    any visitFacINCOP(CSubsetParser::FacINCOPContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": factor : variable INCOP" << endl
                   << endl;

        string factor = ctx->variable()->getText() + ctx->INCOP()->getText();
        lexLogFile << factor << endl
                   << endl;

        auto it = mp.find("factor");
        if (it != mp.end())
            mp["factor"] = factor;
        else
            mp.insert({"factor", factor});

        string type = "incop";
        return type;
    }
    any visitFacDECOP(CSubsetParser::FacDECOPContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": factor : variable DECOP" << endl
                   << endl;

        string factor = ctx->variable()->getText() + ctx->DECOP()->getText();
        lexLogFile << factor << endl
                   << endl;

        auto it = mp.find("factor");
        if (it != mp.end())
            mp["factor"] = factor;
        else
            mp.insert({"factor", factor});

        string type = "decop";
        return type;
    }

    // argument_list
    any visitArgu(CSubsetParser::ArguContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": argument_list : arguments" << endl
                   << endl;

        string argument_list = ctx->arguments()->getText();
        lexLogFile << argument_list << endl
                   << endl;

        auto it = mp.find("argument_list");
        if (it != mp.end())
            mp["argument_list"] = argument_list;
        else
            mp.insert({"argument_list", argument_list});

        return visited;
    }

    any visitNoArgu(CSubsetParser::NoArguContext *ctx) override
    {
        return visitChildren(ctx);
    }

    // arguments
    any visitNoArguExpr(CSubsetParser::NoArguExprContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        any visited = visit(ctx->logic_expression());
        string type = any_cast<string>(visited);
        param_types.push_back(type);

        lexLogFile << "Line " << line << ": arguments : logic_expression" << endl
                   << endl;

        string arguments = ctx->logic_expression()->getText();
        lexLogFile << arguments << endl
                   << endl;

        auto it = mp.find("arguments");
        if (it != mp.end())
            mp["arguments"] = arguments;
        else
            mp.insert({"arguments", arguments});

        int size = 1;
        return size;
    }

    any visitArguCommaExpr(CSubsetParser::ArguCommaExprContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        any visited = visit(ctx->arguments());
        int size = any_cast<int>(visited);
        visited = visit(ctx->logic_expression());
        string type = any_cast<string>(visited);
        param_types.push_back(type);

        lexLogFile << "Line " << line << ": arguments : arguments COMMA logic_expression" << endl
                   << endl;

        string arguments = ctx->arguments()->getText() + ctx->COMMA()->getText() + ctx->logic_expression()->getText();
        lexLogFile << arguments << endl
                   << endl;

        auto it = mp.find("arguments");
        if (it != mp.end())
            mp["arguments"] = arguments;
        else
            mp.insert({"arguments", arguments});

        size++;
        return size;
    }
};