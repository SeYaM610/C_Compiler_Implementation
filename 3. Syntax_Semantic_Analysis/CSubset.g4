grammar CSubset;
import Lexer;

start: program;

program: program unit # ProgUnit | unit # OnlyUnit;

unit:
	var_declaration		# VarDeclar
	| func_declaration	# FuncDeclar
	| func_definition	# FuncDef;

func_declaration:
	type_specifier ID LPAREN parameter_list RPAREN SEMICOLON	# FuncDeclarParam
	| type_specifier ID LPAREN RPAREN SEMICOLON					# FuncDeclarNoParam;

func_definition:
	type_specifier ID LPAREN parameter_list RPAREN compound_statement			# FuncDefParam
	| type_specifier ID LPAREN parameter_list ADDOP RPAREN compound_statement	# ErrorFunc
	| type_specifier ID LPAREN RPAREN compound_statement						# FuncDefNoParam;

parameter_list:
	parameter_list COMMA type_specifier ID	# ParamListTypeID
	| parameter_list COMMA type_specifier	# ParamListType
	| type_specifier ID						# TypeID
	| type_specifier						# Type;

compound_statement:
	LCURL statements RCURL	# ComStmt
	| LCURL RCURL			# ComNoStmt;

var_declaration: type_specifier declaration_list SEMICOLON;

type_specifier:
	INT		# TypeInt
	| FLOAT	# TypeFloat
	| VOID	# TypeVoid;

declaration_list:
	declaration_list COMMA ID							# ListCommaId
	| declaration_list COMMA ID LTHIRD CONST_INT RTHIRD	# ListArray
	| ID												# Id
	| ID LTHIRD CONST_INT RTHIRD						# IdArray
	| ID ADDOP ID										# IdError;

statements:
	statement				# StmtOnly
	| statements statement	# Stmt_stmt;

statement:
	var_declaration																		# StmtVar
	| expression_statement																# StmtExpr
	| compound_statement																# StmtComExpr
	| FOR LPAREN expression_statement expression_statement expression RPAREN statement	# StmtFOR
	| IF LPAREN expression RPAREN statement												# StmtIF
	| IF LPAREN expression RPAREN statement ELSE statement								# StmtIfElse
	| WHILE LPAREN expression RPAREN statement											# StmtWhile
	| PRINTLN LPAREN ID RPAREN SEMICOLON												# StmtPrint
	| RETURN expression SEMICOLON														# StmtReturn;

expression_statement:
	SEMICOLON				# ExprStmtSemi
	| expression SEMICOLON	# ExprStmtExprSemi
	| expression			# ErrorNoSemiColon;

variable:
	ID								# VarOnlyID
	| ID LTHIRD expression RTHIRD	# VarIdLR_Third;

expression:
	logic_expression						# ExprLogic
	| variable ASSIGNOP logic_expression	# ExprVarLogic;

logic_expression:
	rel_expression							# LogicRel
	| rel_expression LOGICOP rel_expression	# LogicRelLOGICOP;

rel_expression:
	simple_expression							# RelExprSim
	| simple_expression RELOP simple_expression	# RelExprSimRELOP;

simple_expression:
	term								# SimExpTerm
	| simple_expression ADDOP term		# SimExpADDOPTerm
	| simple_expression ADDOP ASSIGNOP	# ErrorAssign;

term:
	unary_expression				# TermUnary
	| term MULOP unary_expression	# TermMulUnary;

unary_expression:
	ADDOP unary_expression	# UnaryADDOP
	| NOT unary_expression	# UnaryNOT
	| factor				# UnaryFac;

factor:
	variable							# FacVar
	| ID LPAREN argument_list RPAREN	# FacIdLR_Paren
	| LPAREN expression RPAREN			# FacLR_Paren
	| CONST_INT							# FacINT
	| CONST_FLOAT						# FacFLOAT
	| variable INCOP					# FacINCOP
	| variable DECOP					# FacDECOP;

argument_list: arguments # Argu | # NoArgu;

arguments:
	arguments COMMA logic_expression	# ArguCommaExpr
	| logic_expression					# NoArguExpr;