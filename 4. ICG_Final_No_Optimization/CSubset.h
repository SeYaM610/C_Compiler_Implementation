/*
Changes -> 
1. condition_checking=false; // in Constructor

2. if (sym->getIfArray())
        {
            if (offset == 0)
                asmFile << "MOV EAX, [" << name << " + EBX]\t; Line " << line << endl;
            else
                asmFile << "MOV EAX, [ EBP + ESI ] \t; Line " << line << endl;
        }
        else 
        // IN INCOP & DECOP
        
3. in visitLogicRelLOGICOP function - LogicOP
*/

#pragma once

#include "CSubsetBaseVisitor.h"
#include <iostream>
#include <map>
#include <vector>
#include "SymbolTable.h"

using namespace std;

class CSubset : public CSubsetBaseVisitor
{
    // ofstream lexLogFile;
    // ofstream ErrorFile;

    // map<string, string> mp;
    SymbolTable *symbolTable;

    string currentType;
    // vector<string> param_types;

    // int total_lines;
    // int total_error;

    vector<string> declaredVar;

    ofstream asmFile;
    int NumOfDeclaredVar; // Local var
    string currentAssignedVar;

    string B_true;
    string B_false;
    string S_next;

    bool checkExpr;
    bool condition_checking;
    bool FuncDef;

    string currentFunc;
    int NumOfParams; // Parameter
    string returnVar;

    string returnLabel;

    int NumOfArrayVar;
    vector<pair<string, int>> declaredArrayVar;

public:
    int labelCount = 1;
    string newLabel()
    {
        return ".L" + to_string(labelCount++);
    }
    CSubset()
    {
        symbolTable = new SymbolTable(30);

        currentType = "NULL";
        // total_error = 0;
        // total_lines = 0;
        // if (!asmFile.is_open())
        // {
        asmFile.open("code.asm", ios::out | ios::trunc); // Edited
        if (!asmFile)
        {
            cerr << "Error opening code.asm" << endl;
            return;
        }
        // }
        NumOfDeclaredVar = 0;

        FuncDef = false;
        NumOfParams = 0;
        returnVar = "NULL";

        condition_checking = false;
    }
    any visitStart(CSubsetParser::StartContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        // int line = ctx->getStart()->getLine();

        // lexLogFile << "Line " << line << ": start : program" << endl
        //            << endl;
        // // lexLogFile << ctx->getText() << endl
        // //            << endl;
        // symbolTable->printAllScopeTable();
        // symbolTable->fullexitScope();
        // lexLogFile << "Total errors: " << total_error << endl;

        // return visited;
        asmFile << "format ELF executable 3" << endl
                << "entry main" << endl
                << "segment readable writeable" << endl;
        visitChildren(ctx);

        asmFile << ";-------------------------------" << endl
                << ";\tprint library" << endl
                << ";-------------------------------" << endl
                << ";-------------------------------" << endl;
        asmFile << "";

        asmFile << "print_number:" << endl
                << "\tpush eax" << endl
                << "\tpush ebx" << endl
                << "\tpush ecx" << endl
                << "\tpush edx" << endl
                << "\tpush esi" << endl
                << "\tpush edi" << endl
                << endl
                << "\tsub esp, 32             ; local buffer" << endl
                << endl
                << "\ttest eax, eax" << endl
                << "\tjns .positive" << endl
                << endl
                << "\t; print '-'" << endl
                << "\tpush eax" << endl
                << endl
                << "\tsub esp, 1" << endl
                << "\tmov byte [esp], '-'" << endl
                << endl
                << "\tmov eax, 4              ; sys_write" << endl
                << "\tmov ebx, 1              ; stdout" << endl
                << "\tmov ecx, esp" << endl
                << "\tmov edx, 1" << endl
                << "\tint 0x80" << endl
                << endl
                << "\tadd esp, 1" << endl
                << "\tpop eax" << endl
                << endl
                << "\tneg eax" << endl
                << endl
                << ".positive:" << endl
                << "\tmov ebx, 10" << endl
                << endl
                << "\tlea esi, [esp + 31]" << endl
                << "\tmov byte [esi], 10" << endl
                << "\tdec esi" << endl
                << endl
                << ".convert:" << endl
                << "\txor edx, edx" << endl
                << "\tdiv ebx" << endl
                << endl
                << "\tadd dl, '0'" << endl
                << "\tmov [esi], dl" << endl
                << "\tdec esi" << endl
                << endl
                << "\ttest eax, eax" << endl
                << "\tjnz .convert" << endl
                << endl
                << "\tinc esi" << endl
                << endl
                << "\tlea edx, [esp + 32]" << endl
                << "\tsub edx, esi" << endl
                << endl
                << "\tmov eax, 4              ; sys_write" << endl
                << "\tmov ebx, 1              ; stdout" << endl
                << "\tmov ecx, esi" << endl
                << "\tint 0x80" << endl
                << endl
                << "\tadd esp, 32" << endl
                << endl
                << "\tpop edi" << endl
                << "\tpop esi" << endl
                << "\tpop edx" << endl
                << "\tpop ecx" << endl
                << "\tpop ebx" << endl
                << "\tpop eax" << endl
                << "\tret" << endl;

        return NULL;
    }

    // Program
    any visitOnlyUnit(CSubsetParser::OnlyUnitContext *ctx) override
    {
        any visited = visitChildren(ctx);
        // int line = ctx->getStart()->getLine();

        // asmFile << "segment readable executable" << endl;

        return NULL;
    }
    any visitProgUnit(CSubsetParser::ProgUnitContext *ctx) override
    {
        visitChildren(ctx);

        return NULL;
    }

    // unit
    any visitVarDeclar(CSubsetParser::VarDeclarContext *ctx) override
    {
        visitChildren(ctx);
        for (int i = 0; i < declaredVar.size(); i++)
        {
            int indx = -1;
            for (int j = 0; j < declaredArrayVar.size(); j++)
            {
                if (declaredVar[i] == declaredArrayVar[j].first)
                {
                    indx = j;
                    break;
                }
            }
            if (indx != -1)
            {
                string name = declaredArrayVar[indx].first;
                int size = declaredArrayVar[indx].second;
                asmFile << "    " << name << " dd " << size << " DUP (0)" << endl;
                symbolTable->insert(name, "ID", currentType, true, "NULL", 0);
            }
            else
            {
                string name = declaredVar[i];
                asmFile << "    " << name << " dd 1 DUP (0)" << endl;
                symbolTable->insert(declaredVar[i], "ID", currentType, false, "NULL", 0);
            }
        }
        declaredVar.clear();

        // for (int i = 0; i < declaredArrayVar.size(); i++)
        // {
        //     string name = declaredArrayVar[i].first;
        //     int size = declaredArrayVar[i].second;
        //     asmFile << "    " << name << " dd " << size << " DUP (0)" << endl;
        //     symbolTable->insert(name, "ID", currentType, true, "NULL", 0);
        // }
        declaredArrayVar.clear();

        return NULL;
    }
    any visitFuncDef(CSubsetParser::FuncDefContext *ctx) override
    {
        if (!FuncDef)
        {
            asmFile << "segment readable executable" << endl;
            FuncDef = true;
        }
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();
        return NULL;
    }

    // Func Declaration
    // any visitFuncDeclarParam(CSubsetParser::FuncDeclarParamContext *ctx) override
    // {
    //     return NULL;
    // }

    // any visitFuncDeclarNoParam(CSubsetParser::FuncDeclarNoParamContext *ctx) override
    // {
    //     return NULL;
    // }

    // func_definition
    any visitFuncDefNoParam(CSubsetParser::FuncDefNoParamContext *ctx) override
    {
        symbolTable->enterScope();
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        currentFunc = name;
        // SymbolInfo *sym = symbolTable->lookUp(name);
        // if (sym == nullptr)
        // {
        //     string return_type = ctx->type_specifier()->getText();
        //     symbolTable->insert(name, "ID", "Func", false, return_type);
        // }
        asmFile << name << ":" << endl
                << "\tPUSH EBP" << endl
                << "\tMOV EBP, ESP" << endl;

        string L = newLabel();
        returnLabel = L;

        NumOfDeclaredVar = 0;
        visitChildren(ctx);

        asmFile << L << ":" << endl;
        if (currentFunc == "main")
        {
            asmFile << "\tADD ESP, " << 4 * NumOfDeclaredVar << endl
                    << "\tPOP EBP" << endl
                    << "\tMOV EAX,1" << endl
                    << "\tXOR EBX, EBX" << endl
                    << "\tINT 0x80" << endl
                    << "\tPOP EBP" << endl
                    << "\tRET" << endl;
        }

        else
        {
            asmFile << "\tADD ESP, " << NumOfDeclaredVar * 4 << endl
                    << "\tPOP EBP" << endl;
            asmFile << "\tRET" << endl;
        }

        NumOfDeclaredVar = 0;
        symbolTable->exitScope();

        // lexLogFile << "Line " << line << ": func_definition : type_specifier ID LPAREN RPAREN compound_statement" << endl
        //            << endl;

        return NULL;
    }

    any visitFuncDefParam(CSubsetParser::FuncDefParamContext *ctx) override
    {
        currentFunc = ctx->ID()->getText();
        asmFile << currentFunc << ":" << endl;
        asmFile << "\tPUSH EBP" << endl
                << "\tMOV EBP , ESP" << endl;

        symbolTable->enterScope();
        NumOfParams = 0;
        visit(ctx->parameter_list());

        string L = newLabel();
        returnLabel = L;
        NumOfDeclaredVar = 0;
        visit(ctx->compound_statement());

        asmFile << L << ":" << endl;
        if (currentFunc == "main")
        {
            asmFile << "\tADD ESP, " << 4 * NumOfDeclaredVar << endl
                    << "\tPOP EBP" << endl
                    << "\tMOV EAX,1" << endl
                    << "\tXOR EBX, EBX" << endl
                    << "\tINT 0x80" << endl
                    << "\tPOP EBP" << endl
                    << "\tRET" << endl;
        }

        else
        {
            asmFile << "\tADD ESP, " << NumOfDeclaredVar * 4 << endl
                    << "\tPOP EBP" << endl;
            if (NumOfParams != 0)
                asmFile << "\tRET " << NumOfParams * 4 << endl;
            else
                asmFile << "\tRET" << endl;
        }

        NumOfParams = 0;
        NumOfDeclaredVar = 0;
        symbolTable->exitScope();

        return NULL;
    }

    // Parameter list
    any visitTypeID(CSubsetParser::TypeIDContext *ctx) override
    {
        visitChildren(ctx);
        string name = ctx->ID()->getText();
        NumOfParams++;
        symbolTable->insert(name, "ID", "Param", false, "NULL", NumOfParams);
        return NULL;
    }

    any visitParamListTypeID(CSubsetParser::ParamListTypeIDContext *ctx) override
    {

        string name = ctx->ID()->getText();
        NumOfParams++;
        symbolTable->insert(name, "ID", "Param", false, "NULL", NumOfParams);
        visitChildren(ctx);
        return NULL;
    }

    // var_declaration
    any visitVar_declaration(CSubsetParser::Var_declarationContext *ctx) override
    {
        any visited = visitChildren(ctx);

        // any visited = visit(ctx->type_specifier());
        // visit(ctx->declaration_list());

        // int line = ctx->getStart()->getLine();

        return NULL;
    }

    // declaration_list
    any visitId(CSubsetParser::IdContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        declaredVar.push_back(name);
        // SymbolInfo *sym = symbolTable->lookUpLocal(name);

        // if (sym == nullptr)
        // symbolTable->insert(name, "ID", currentType, false, "NULL");

        // any visited = visitChildren(ctx);

        return NULL;
    }
    any visitListCommaId(CSubsetParser::ListCommaIdContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();
        declaredVar.push_back(name);

        visitChildren(ctx);

        // lexLogFile << "Line " << line << ": declaration_list : declaration_list COMMA ID" << endl
        //            << endl;
        // lexLogFile << declaration_list << endl
        //            << endl;
        return NULL;
    }
    any visitListArray(CSubsetParser::ListArrayContext *ctx) override
    {
        string name = ctx->ID()->getText();
        int size = stoi(ctx->CONST_INT()->getText());
        declaredArrayVar.push_back({name, size});
        declaredVar.push_back(name);

        visitChildren(ctx);

        return NULL;
    }
    any visitIdArray(CSubsetParser::IdArrayContext *ctx) override
    {
        string name = ctx->ID()->getText();
        int size = stoi(ctx->CONST_INT()->getText());
        declaredArrayVar.push_back({name, size});
        declaredVar.push_back(name);

        return NULL;
    }

    // statements
    any visitStmtOnly(CSubsetParser::StmtOnlyContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();
        // if(line>3)  asmFile << ".L"<<line-3<<":"<<endl;

        visitChildren(ctx);

        // lexLogFile << "Line " << line << ": statements : statement" << endl
        //            << endl;

        return NULL;
    }
    any visitStmt_stmt(CSubsetParser::Stmt_stmtContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        string L = newLabel();
        S_next = L;

        visit(ctx->statements());

        asmFile << L << ":" << endl;

        string LL = newLabel();
        S_next = LL;
        // asmFile << line << " : " << S_next << endl;
        visit(ctx->statement());
        asmFile << LL << ":" << endl;

        // lexLogFile << "Line " << line << ": statements : statements statement" << endl
        //            << endl;

        return NULL;
    }

    // statement
    any visitStmtVar(CSubsetParser::StmtVarContext *ctx) override
    {
        visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        lexLogFile << "Line " << line << ": statement : var_declaration" << endl
                   << endl;

        reverse(declaredVar.begin(), declaredVar.end());
        reverse(declaredArrayVar.begin(), declaredArrayVar.end());
        for (int i = 0; i < declaredVar.size(); i++)
        {
            int indx = -1;
            for (int j = 0; j < declaredArrayVar.size(); j++)
            {
                if (declaredVar[i] == declaredArrayVar[j].first)
                {
                    indx = j;
                    break;
                }
            }
            if (indx != -1)
            {
                string name = declaredArrayVar[indx].first;
                int size = declaredArrayVar[indx].second;
                asmFile << "\tSUB ESP, " << size * 4 << endl;
                NumOfDeclaredVar += size;
                symbolTable->insert(name, "ID", currentType, true, "NULL", NumOfDeclaredVar);
            }
            else
            {
                asmFile << "\tSUB ESP, 4" << endl;
                NumOfDeclaredVar++;
                symbolTable->insert(declaredVar[i], "ID", currentType, false, "NULL", NumOfDeclaredVar);
            }
        }

        declaredVar.clear();

        // reverse(declaredArrayVar.begin(), declaredArrayVar.end());
        // for (int i = 0; i < declaredArrayVar.size(); i++)
        // {
        //     string name = declaredArrayVar[i].first;
        //     int size = declaredArrayVar[i].second;
        //     asmFile << "\tSUB ESP, " << size * 4 << endl;
        //     NumOfDeclaredVar += size;
        //     symbolTable->insert(name, "ID", currentType, true, "NULL", NumOfDeclaredVar);
        // }

        declaredArrayVar.clear();

        return NULL;
    }

    any visitStmtFOR(CSubsetParser::StmtFORContext *ctx) override
    {
        string L_initialization = newLabel();
        asmFile << L_initialization << ":" << endl;
        visit(ctx->expression_statement()[0]); // initialization

        string L_condtition = newLabel();
        asmFile << L_condtition << ":" << endl;

        B_true = newLabel();
        B_false = newLabel();
        string b_true = B_true;
        string b_false = B_false;
        visit(ctx->expression_statement()[1]); // Condition checking

        string L_inc = newLabel();
        asmFile << L_inc << ":" << endl;
        visit(ctx->expression()); // increement
        asmFile << "\tJMP " << L_condtition << endl;

        // B_true statement
        asmFile << b_true << ":" << endl;
        S_next = L_inc;
        visit(ctx->statement());
        asmFile << "\tJMP " << L_inc << endl;

        // Loop exit
        asmFile << b_false << ":" << endl;

        return NULL;
    }

    any visitStmtWhile(CSubsetParser::StmtWhileContext *ctx) override
    {
        string L_condtition = newLabel();
        asmFile << L_condtition << ":" << endl;

        B_true = newLabel();
        B_false = newLabel();
        string b_true = B_true;
        string b_false = B_false;
        condition_checking = true;
        visit(ctx->expression()); // Condition checking
        condition_checking = false;

        // B_true statement
        asmFile << b_true << ":" << endl;
        S_next = L_condtition;
        visit(ctx->statement());
        asmFile << "\tJMP " << L_condtition << endl;

        // Loop exit
        asmFile << b_false << ":" << endl;

        return NULL;
    }

    any visitStmtIF(CSubsetParser::StmtIFContext *ctx) override
    {
        B_true = newLabel();
        B_false = newLabel();
        string b_true = B_true;
        string b_false = B_false;

        checkExpr = false;
        visit(ctx->expression());
        checkExpr = true;

        asmFile << b_true << ":" << endl;
        visit(ctx->statement());
        asmFile << b_false << ":" << endl;

        return NULL;
    }

    any visitStmtIfElse(CSubsetParser::StmtIfElseContext *ctx) override
    {
        B_true = newLabel();
        B_false = newLabel();
        string b_true = B_true;
        string b_false = B_false;
        string s_next = S_next;

        checkExpr = false;
        visit(ctx->expression());
        checkExpr = true;

        asmFile << b_true << ":" << endl;
        visit(ctx->statement()[0]);
        asmFile << "\tJMP " << s_next << endl;

        asmFile << b_false << ":" << endl;
        visit(ctx->statement()[1]);

        return NULL;
    }

    any visitStmtPrint(CSubsetParser::StmtPrintContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        string name = ctx->ID()->getText();

        SymbolInfo *sym = symbolTable->lookUp(name);
        int offset = sym->getOffset();
        if (offset == 0)
            asmFile << "\tMOV EAX, [" << name << "] \t; Line " << line << endl;
        else if (sym->getTypeName() == "Param")
            asmFile << "\tMOV EAX, [EBP+" << offset << "] \t; Line " << line << endl;
        else
            asmFile << "\tMOV EAX, [EBP-" << offset << "] \t; Line " << line << endl;

        asmFile << "\tCALL print_number" << endl;

        // lexLogFile << "Line " << line << ": statement : PRINTLN LPAREN ID RPAREN SEMICOLON" << endl
        //            << endl;

        // string statement = ctx->PRINTLN()->getText() + ctx->LPAREN()->getText() + ctx->ID()->getText() + ctx->RPAREN()->getText() + ctx->SEMICOLON()->getText();
        // lexLogFile << statement << endl
        //            << endl;

        return NULL;
    }

    any visitStmtReturn(CSubsetParser::StmtReturnContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        asmFile << "\tJMP " << returnLabel << endl;

        // lexLogFile << "Line " << line << ": statement : RETURN expression SEMICOLON" << endl
        //            << endl;

        return NULL;
    }

    // variable
    any visitVarOnlyID(CSubsetParser::VarOnlyIDContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();
        string variable = ctx->ID()->getText();
        currentAssignedVar = variable;
        returnVar = variable;
        // SymbolInfo *sym = symbolTable->lookUp(variable);

        // lexLogFile << "Line " << line << ": variable : ID" << endl
        //            << endl;

        // lexLogFile << variable << endl
        //            << endl;

        return NULL;
    }
    any visitVarIdLR_Third(CSubsetParser::VarIdLR_ThirdContext *ctx) override
    {
        visit(ctx->expression());
        asmFile << "\tMOV EBX , 4" << endl
                << "\tMUL EBX" << endl;

        string name = ctx->ID()->getText();
        currentAssignedVar = name;
        SymbolInfo *sym = symbolTable->lookUp(name);
        int base_offset = sym->getOffset();

        if (base_offset == 0)
        {
            asmFile << "\tMOV EBX , EAX" << endl;
        }
        else
        {
            asmFile << "\tMOV EBX , " << base_offset << endl
                    << "\tSUB EBX , EAX" << endl
                    << "\tMOV ESI , EAX" << endl
                    << "\tNEG ESI" << endl;
        }

        return NULL;
    }

    // expression
    any visitExprLogic(CSubsetParser::ExprLogicContext *ctx) override
    {
        visit(ctx->logic_expression());

        int line = ctx->getStart()->getLine();

        // lexLogFile << "Line " << line << ": expression : logic_expression" << endl
        //            << endl;

        // string expression = ctx->logic_expression()->getText();
        // lexLogFile << expression << endl
        //            << endl;

        return NULL;
    }

    any visitExprVarLogic(CSubsetParser::ExprVarLogicContext *ctx) override
    {
        int line = ctx->getStart()->getLine();
        // asmFile<<".L"<<line<<endl;
        // any visited = visitChildren(ctx);

        B_true = newLabel();
        B_false = newLabel();

        checkExpr = true;
        visit(ctx->logic_expression());
        checkExpr = false;

        asmFile << "\tPUSH EAX" << endl;
        visit(ctx->variable());
        asmFile << "\tPOP EAX" << endl;

        SymbolInfo *sym = symbolTable->lookUp(currentAssignedVar);
        int offset = sym->getOffset();
        string name = sym->getName();

        if (sym->getIfArray())
        {
            if (offset == 0)
                asmFile << "\tMOV [" << name << " + EBX], EAX \t; Line " << line << endl;
            else
                asmFile << "\tMOV [EBP + ESI], EAX \t; Line " << line << endl;
        }
        else if (offset == 0)
            asmFile << "\tMOV [" << name << "], EAX \t; Line " << line << endl;
        else if (sym->getTypeName() == "Param")
            asmFile << "\tMOV [EBP+" << offset << "], EAX \t; Line " << line << endl;
        else
            asmFile << "\tMOV [EBP-" << offset << "], EAX \t; Line " << line << endl;

        asmFile << "\tPUSH EAX" << endl
                << "\tPOP EAX" << endl;

        // lexLogFile << "Line " << line << ": expression : variable ASSIGNOP logic_expression" << endl
        //            << endl;

        // string expression = ctx->variable()->getText() + ctx->ASSIGNOP()->getText() + mp["logic_expression"];
        // lexLogFile << expression << endl
        //            << endl;

        return NULL;
    }

    // logic_expression
    any visitLogicRel(CSubsetParser::LogicRelContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        visit(ctx->rel_expression());

        int line = ctx->getStart()->getLine();

        // lexLogFile << "Line " << line << ": logic_expression : rel_expression" << endl
        //            << endl;

        // string logic_expression = mp["rel_expression"];
        // lexLogFile << logic_expression << endl
        //            << endl;

        return NULL;
    }

    any visitLogicRelLOGICOP(CSubsetParser::LogicRelLOGICOPContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        bool temp = checkExpr;
        checkExpr=false;
        if (ctx->LOGICOP()->getText() == "&&")
        {
            string sec_cond = newLabel();
            string temp = B_true;
            B_true = sec_cond;
            visit(ctx->rel_expression()[0]);
            asmFile << sec_cond << ":" << endl;
            B_true = temp;
            visit(ctx->rel_expression()[1]);
        }
        else
        {
            string sec_cond = newLabel();
            string temp = B_false;
            B_false = sec_cond;
            visit(ctx->rel_expression()[0]);
            asmFile << sec_cond << ":" << endl;
            B_false = temp;
            visit(ctx->rel_expression()[1]);
        }
        checkExpr=temp;

        if (checkExpr)
        {
            // visit(ctx->rel_expression()[0]);
            // asmFile << "\tCMP EAX, 0" << endl;
            // if (ctx->LOGICOP()->getText() == "&&")
            // {
            //     string trueLabel = newLabel();
            //     string falseLabel = newLabel();
            //     string endLabel = newLabel();
            //     string L = newLabel();

            //     asmFile << "\tJNE " << trueLabel << endl
            //             << "\tJMP " << endLabel << endl;
            //     asmFile << trueLabel << ":" << endl;
            //     visit(ctx->rel_expression()[1]);
            //     asmFile << "\tCMP EAX, 0" << endl
            //             << "\tJNE " << falseLabel << endl
            //             << "\tJMP " << endLabel << endl;
            //     asmFile << falseLabel << ":" << endl
            //             << "\tMOV EAX, 1       ; Line " << line << endl
            //             << "\tJMP " << L << endl;
            //     asmFile << endLabel << ":" << endl
            //             << "\tMOV EAX, 0" << endl
            //             << L << ":" << endl;
            // }
            // else
            // {
            //     string trueLabel = newLabel();
            //     string falseLabel = newLabel();
            //     string endLabel = newLabel();
            //     string L = newLabel();

            //     asmFile << "\tJNE " << falseLabel << endl
            //             << "\tJMP " << trueLabel << endl;
            //     asmFile << trueLabel << ":" << endl;
            //     visit(ctx->rel_expression()[1]);
            //     asmFile << "\tCMP EAX, 0" << endl
            //             << "\tJNE " << falseLabel << endl
            //             << "\tJMP " << endLabel << endl;
            //     asmFile << falseLabel << ":" << endl
            //             << "\tMOV EAX, 1       ; Line " << line << endl
            //             << "\tJMP " << L << endl;
            //     asmFile << endLabel << ":" << endl
            //             << "\tMOV EAX, 0" << endl
            //             << L << ":" << endl;
            // }
            string L3 = newLabel();
            asmFile << B_true << ":" << endl
                    << "\tMOV EAX, 1 \t; Line " << line << endl
                    << "\tJMP " << L3 << endl
                    << B_false << ":" << endl
                    << "\tMOV EAX, 0" << endl
                    << L3 << ":" << endl;
            
        }
        // lexLogFile << "Line " << line << ": logic_expression : rel_expression LOGICOP rel_expression" << endl
        //            << endl;

        return NULL;
    }

    // rel_expression
    any visitRelExprSim(CSubsetParser::RelExprSimContext *ctx) override
    {
        visit(ctx->simple_expression());

        int line = ctx->getStart()->getLine();

        // lexLogFile << "Line " << line << ": rel_expression : simple_expression" << endl
        //            << endl;

        // string rel_expression = mp["simple_expression"];
        // lexLogFile << rel_expression << endl
        //            << endl;

        return NULL;
    }

    any visitRelExprSimRELOP(CSubsetParser::RelExprSimRELOPContext *ctx) override
    {
        int line = ctx->getStart()->getLine();

        visit(ctx->simple_expression()[1]);

        asmFile << "\tMOV EDX, EAX" << endl
                << "\tPUSH EDX" << endl;

        visit(ctx->simple_expression()[0]);

        asmFile << "\tPOP EDX" << endl;
        asmFile << "\tCMP EAX, EDX" << endl;

        if (ctx->RELOP()->getText() == "<=")
        {
            asmFile << "\tJLE " << B_true << endl
                    << "\tJMP " << B_false << endl;
        }
        else if (ctx->RELOP()->getText() == "<")
        {
            asmFile << "\tJL " << B_true << endl
                    << "\tJMP " << B_false << endl;
        }
        else if (ctx->RELOP()->getText() == ">=")
        {
            asmFile << "\tJGE " << B_true << endl
                    << "\tJMP " << B_false << endl;
        }
        else if (ctx->RELOP()->getText() == ">")
        {
            asmFile << "\tJG " << B_true << endl
                    << "\tJMP " << B_false << endl;
        }
        else if (ctx->RELOP()->getText() == "!=")
        {
            asmFile << "\tJNE " << B_true << endl
                    << "\tJMP " << B_false << endl;
        }
        else if (ctx->RELOP()->getText() == "==")
        {
            asmFile << "\tJE " << B_true << endl
                    << "\tJMP " << B_false << endl;
        }

        if (checkExpr)
        {
            string L3 = newLabel();
            asmFile << B_true << ":" << endl
                    << "\tMOV EAX, 1 \t; Line " << line << endl
                    << "\tJMP " << L3 << endl
                    << B_false << ":" << endl
                    << "\tMOV EAX, 0" << endl
                    << L3 << ":" << endl;
        }
        // lexLogFile << "Line " << line << ": rel_expression : simple_expression RELOP simple_expression" << endl
        //            << endl;

        // string rel_expression = ctx->simple_expression()[0]->getText() + ctx->RELOP()->getText() + ctx->simple_expression()[1]->getText();
        // lexLogFile << rel_expression << endl
        //            << endl;

        return NULL;
    }

    // simple_expression
    any visitSimExpTerm(CSubsetParser::SimExpTermContext *ctx) override
    {
        visit(ctx->term());

        int line = ctx->getStart()->getLine();

        // lexLogFile << "Line " << line << ": simple_expression : term" << endl
        //            << endl;

        // string simple_expression = ctx->term()->getText();
        // lexLogFile << simple_expression << endl
        //            << endl;

        return NULL;
    }

    any visitSimExpADDOPTerm(CSubsetParser::SimExpADDOPTermContext *ctx) override
    {
        int line = ctx->getStart()->getLine();
        visit(ctx->simple_expression());

        asmFile << "\tMOV EDX, EAX" << endl;

        asmFile << "\tPUSH EDX" << endl;

        visit(ctx->term());
        asmFile << "\tPOP EDX" << endl;

        if (ctx->ADDOP()->getText() == "+")
            asmFile << "\tADD EAX, EDX" << endl;
        else
        // asmFile << "\tSUB EAX, EDX" << endl;                                               // Edited SUB
        {
            asmFile << "\tSUB EDX, EAX" << endl;
            asmFile << "\tMOV EAX, EDX" << endl;
        }
        asmFile << "\tPUSH EAX" << endl
                << "\tPOP EAX" << "\t\t; Line " << line << endl;

        // lexLogFile << "Line " << line << ": simple_expression : simple_expression ADDOP term" << endl
        //            << endl;

        return NULL;
    }

    // term
    any visitTermUnary(CSubsetParser::TermUnaryContext *ctx) override
    {
        visit(ctx->unary_expression());

        int line = ctx->getStart()->getLine();

        // lexLogFile << "Line " << line << ": term : unary_expression" << endl
        //            << endl;

        // string term = ctx->unary_expression()->getText();
        // lexLogFile << term << endl
        //            << endl;

        return NULL;
    }

    any visitTermMulUnary(CSubsetParser::TermMulUnaryContext *ctx) override
    {
        // any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        // visit(ctx->unary_expression());
        // asmFile << "\tMOV ECX, EAX" << endl;
        visit(ctx->term());

        asmFile << "\tPUSH EAX" << endl;
        visit(ctx->unary_expression());
        asmFile << "\tMOV ECX, EAX" << endl;
        asmFile << "\tPOP EAX" << endl;

        asmFile << "\tCWD" << endl;

        if (ctx->MULOP()->getText() == "*")
            asmFile << "\tMUL ECX" << endl;
        else if (ctx->MULOP()->getText() == "/")
            asmFile << "\tDIV ECX" << endl;
        else
        {
            asmFile << "\tDIV ECX" << endl
                    << "\tPUSH EDX" << endl
                    << "\tPOP EAX       ; Line " << line << endl;
        }

        // lexLogFile << "Line " << line << ": term : term MULOP unary_expression" << endl

        return NULL;
    }

    // unary_expression
    any visitUnaryADDOP(CSubsetParser::UnaryADDOPContext *ctx) override
    {
        visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        if (ctx->ADDOP()->getText() == "-")
        {
            asmFile << "\tNEG EAX" << endl
                    << "\tPUSH EAX" << endl
                    << "\tPOP EAX \t; Line " << line << endl;
        }

        // lexLogFile << "Line " << line << ": unary_expression : ADDOP unary_expression" << endl
        //            << endl;

        // string unary_expression = ctx->ADDOP()->getText() + ctx->unary_expression()->getText();
        // lexLogFile << unary_expression << endl
        //            << endl;

        return NULL;
    }
    any visitUnaryNOT(CSubsetParser::UnaryNOTContext *ctx) override
    {
        visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        // asmFile << "NEG EAX" << endl
        //         << "PUSH EAX" << endl
        //         << "POP EAX \t; Line " << line << endl;

        // lexLogFile << "Line " << line << ": unary_expression : NOT unary_expression" << endl
        //            << endl;

        // string unary_expression = ctx->NOT()->getText() + ctx->unary_expression()->getText();
        // lexLogFile << unary_expression << endl
        //            << endl;

        return NULL;
    }
    any visitUnaryFac(CSubsetParser::UnaryFacContext *ctx) override
    {
        visit(ctx->factor());

        int line = ctx->getStart()->getLine();

        // lexLogFile << "Line " << line << ": unary_expression : factor" << endl
        //            << endl;

        // string unary_expression = ctx->factor()->getText();
        // lexLogFile << unary_expression << endl
        //            << endl;

        return NULL;
    }

    // factor
    any visitFacVar(CSubsetParser::FacVarContext *ctx) override
    {
        visit(ctx->variable());

        int line = ctx->getStart()->getLine();

        SymbolInfo *sym = symbolTable->lookUp(currentAssignedVar);
        int offset = sym->getOffset();
        string name = sym->getName();

        if (sym->getIfArray())
        {
            if (offset == 0)
                asmFile << "\tMOV EAX, [" << name << " + EBX]\t; Line " << line << endl;
            else
                asmFile << "\tMOV EAX, [EBP + ESI]\t; Line " << line << endl;
        }
        else if (offset == 0)
            asmFile << "\tMOV EAX, [" << name << "] \t; Line " << line << endl;
        else if (sym->getTypeName() == "Param")
            asmFile << "\tMOV EAX, [EBP+" << offset << "] \t; Line " << line << endl;
        else
            asmFile << "\tMOV EAX, [EBP-" << offset << "] \t; Line " << line << endl;

        // lexLogFile << "Line " << line << ": factor : variable" << endl
        //            << endl;

        return NULL;
    }

    any visitFacIdLR_Paren(CSubsetParser::FacIdLR_ParenContext *ctx) override
    {
        int line = ctx->getStart()->getLine();
        visit(ctx->argument_list());

        string funcCallee = ctx->ID()->getText();
        asmFile << "\tCALL " << funcCallee << endl
                << "\tPUSH EAX" << endl
                << "\tPOP EAX; \tLine " << line << endl;

        return NULL;
    }

    any visitFacLR_Paren(CSubsetParser::FacLR_ParenContext *ctx) override
    {
        visit(ctx->expression());

        int line = ctx->getStart()->getLine();

        // lexLogFile << "Line " << line << ": factor : LPAREN expression RPAREN" << endl
        //            << endl;

        // string factor = ctx->LPAREN()->getText() + ctx->expression()->getText() + ctx->RPAREN()->getText();
        // lexLogFile << factor << endl
        //            << endl;

        return NULL;
    }
    any visitFacINT(CSubsetParser::FacINTContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        asmFile << "\tMOV EAX, " << ctx->CONST_INT()->getText()
                << "\t\t; Line " << line << endl;

        // lexLogFile << "Line " << line << ": factor : CONST_INT" << endl
        //            << endl;

        // string factor = ctx->CONST_INT()->getText();
        // lexLogFile << factor << endl
        //            << endl;

        return NULL;
    }
    any visitFacFLOAT(CSubsetParser::FacFLOATContext *ctx) override
    {
        any visited = visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        asmFile << "\tMOV EAX, " << ctx->CONST_FLOAT()->getText()
                << "\t\t; Line " << line << endl;

        // lexLogFile << "Line " << line << ": factor : CONST_FLOAT" << endl
        //            << endl;

        return NULL;
    }

    any visitFacINCOP(CSubsetParser::FacINCOPContext *ctx) override
    {
        visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        SymbolInfo *sym = symbolTable->lookUp(currentAssignedVar);
        int offset = sym->getOffset();
        string name = sym->getName();

        if (sym->getIfArray())
        {
            if (offset == 0)
                asmFile << "MOV EAX, [" << name << " + EBX]\t; Line " << line << endl;
            else
                asmFile << "MOV EAX, [ EBP + ESI ] \t; Line " << line << endl;
        }
        else if (offset == 0)
            asmFile << "\tMOV EAX, [" << name << "] \t; Line " << line << endl;
        else if (sym->getTypeName() == "Param")
            asmFile << "\tMOV EAX, [EBP+" << offset << "] \t; Line " << line << endl;
        else
            asmFile << "\tMOV EAX, [EBP-" << offset << "] \t; Line " << line << endl;

        asmFile << "\tPUSH EAX" << endl
                << "\tINC EAX" << endl;

        if (sym->getIfArray())
        {
            if (offset == 0)
                asmFile << "MOV [" << name << " + EBX], EAX \t; Line " << line << endl;
            else
                asmFile << "MOV [ EBP + ESI ], EAX \t; Line " << line << endl;
        }
        else if (offset == 0)
            asmFile << "\tMOV [" << name << "], EAX \t; Line " << line << endl;
        else if (sym->getTypeName() == "Param")
            asmFile << "\tMOV [EBP+" << offset << "], EAX \t; Line " << line << endl;
        else
            asmFile << "\tMOV [EBP-" << offset << "], EAX \t; Line " << line << endl;

        asmFile << "\tPOP EAX\t;Line " << line << endl;

        // lexLogFile << "Line " << line << ": factor : variable INCOP" << endl
        //            << endl;

        // string factor = ctx->variable()->getText() + ctx->INCOP()->getText();
        // lexLogFile << factor << endl
        //            << endl;

        return NULL;
    }
    any visitFacDECOP(CSubsetParser::FacDECOPContext *ctx) override
    {
        visitChildren(ctx);
        int line = ctx->getStart()->getLine();

        SymbolInfo *sym = symbolTable->lookUp(currentAssignedVar);
        int offset = sym->getOffset();
        string name = sym->getName();

        if (sym->getIfArray())
        {
            if (offset == 0)
                asmFile << "MOV EAX, [" << name << " + EBX]\t; Line " << line << endl;
            else
                asmFile << "MOV EAX, [ EBP + ESI ] \t; Line " << line << endl;
        }
        else if (offset == 0)
            asmFile << "\tMOV EAX, [" << name << "] \t; Line " << line << endl;
        else if (sym->getTypeName() == "Param")
            asmFile << "\tMOV EAX, [EBP+" << offset << "] \t; Line " << line << endl;
        else
            asmFile << "\tMOV EAX, [EBP-" << offset << "] \t; Line " << line << endl;

        asmFile << "\tPUSH EAX" << endl
                << "\tDEC EAX" << endl;

        if (sym->getIfArray())
        {
            if (offset == 0)
                asmFile << "MOV [" << name << " + EBX], EAX \t; Line " << line << endl;
            else
                asmFile << "MOV [ EBP + ESI ], EAX \t; Line " << line << endl;
        }
        else if (offset == 0)
            asmFile << "\tMOV [" << name << "], EAX \t; Line " << line << endl;
        else if (sym->getTypeName() == "Param")
            asmFile << "\tMOV [EBP+" << offset << "], EAX \t; Line " << line << endl;
        else
            asmFile << "\tMOV [EBP-" << offset << "], EAX \t; Line " << line << endl;

        asmFile << "\tPOP EAX\t;Line " << line << endl;

        if (condition_checking)
        {
            asmFile << "\tCMP EAX, 0" << endl
                    << "\tJNE " << B_true << endl
                    << "\tJMP " << B_false << endl;
        }

        // lexLogFile << "Line " << line << ": factor : variable DECOP" << endl
        //            << endl;

        // string factor = ctx->variable()->getText() + ctx->DECOP()->getText();
        // lexLogFile << factor << endl
        //            << endl;

        return NULL;
    }

    any visitNoArguExpr(CSubsetParser::NoArguExprContext *ctx) override
    {
        visitChildren(ctx);
        asmFile << "\tPUSH EAX" << endl;
        return NULL;
    }

    any visitArguCommaExpr(CSubsetParser::ArguCommaExprContext *ctx) override
    {
        visitChildren(ctx);
        asmFile << "\tPUSH EAX" << endl;
        return NULL;
    }
};