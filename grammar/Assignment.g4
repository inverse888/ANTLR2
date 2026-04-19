grammar Assignment;

program
    : statement* EOF
    ;

statement
    : ID '=' expr ';'
    ;

expr
    : term (('+' term)*)
    ;

term
    : factor (('*' | '/' | '%') factor)*
    ;

factor
    : INT
    | ID
    | '(' expr ')'
    ;

ID  : [a-zA-Z_][a-zA-Z0-9_]* ;
INT : [0-9]+ ;
WS  : [ \t\r\n]+ -> skip ;