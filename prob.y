%{
  #include <stdio.h>
  #include <ctype.h>
  #include <stdlib.h>
  #include <string.h>
  #include <stdbool.h>

    int yylex();
    int yyerror(char *);
    extern FILE *yyin;
///////GLOBAL VARIABLES /////////
    int idx=0;
    int idx1=0;
    int counter=0;
    char str[100];
    char type[100];
    int w;
    bool flag =true;
    bool iflag=false;
    char nxt[100];
    char loop[100];

//////////// STACK //////////////////

struct StackNode {
    int data;
    struct StackNode* next;
    };
  
struct StackNode* newNode(int data)
    {
      struct StackNode* stackNode = 
      (struct StackNode*)
      malloc(sizeof(struct StackNode));
      stackNode->data = data;
      stackNode->next = NULL;
      return stackNode;
}
  
int isEmpty(struct StackNode* root)
{
    return !root;
}
  
void push(struct StackNode** root, int data)
{
    struct StackNode* stackNode = newNode(data);
    stackNode->next = *root;
    *root = stackNode;
  //  printf("%d pushed to stack\n", data);
}
  
int pop(struct StackNode** root)
   {
    if (isEmpty(*root))
        return -1;
    struct StackNode* temp = *root;
    *root = (*root)->next;
    int popped = temp->data;
    free(temp);
  
    return popped;
  }

int peek(struct StackNode* root)
{
    if (isEmpty(root))
        return -1;
    return root->data;
}

//////////// SYMBOL TABLE /////////////

 struct Node{
        char type[20];
        int w;
    };

  struct Row{
        int address;
        char lexeme [20];
        char type [50];
        struct Row* next;
        // struct Row* parent;
        // struct Row* scope;
    };

struct SymbolTable{
    struct Row* head;
    struct Row* tail;
    struct SymbolTable* prev;
};

/////////////

   // struct Row* global = NULL;

////////////
    struct Row* global = NULL;
    struct SymbolTable* symtop=NULL;
    struct SymbolTable* symhead=NULL;
  // struct Row* top = NULL;
    struct Row* head = NULL;
    struct StackNode* st = NULL;
    
    struct s{
        char istrue[20];
        char isfalse[20];
        char code[500];
        char op[20];
        struct s* left;
        struct s* right;
    };
    struct tc{
        char addr[20];
        char type[10];
        bool flag;
        char etype[20];
           };

    ///////
    char* gen_label();
    char* gen_var();
    bool isDeclared(struct SymbolTable* s,char lexeme[]);
    int check(struct SymbolTable* s,char lexeme[],char type[]);
    void insert(struct SymbolTable* s,int addr , char lexeme [ ], char type[]);
    void constructSymTable(struct SymbolTable* s,struct SymbolTable* prev);
    void printSymTable();
    char* typecast(struct tc* $$,struct tc* v1,char* op,struct tc* v2 );
    char* getType(struct SymbolTable* s,char lexeme[]);
    void traversal(struct s* node);
    char* itoa(int num);
    int getSize(struct SymbolTable* s,char var_name[]);

%}

%union{
    char addr[20];
    struct tc* tc;
    struct Node* Node;
    struct SymbolTable* SymbolTable;
    struct s* s;
}

%type<s> B; 
%token <addr> FNUM NUM ID INT FLOAT CHAR INC DEC RELOP IF WHILE ELSE BOOLTRUE BOOLFALSE OR AND BOOL BREAK CONTINUE
%type <Node> TYPE 
%type <addr> EXPR I W 
%type <tc> E T

/* %type <SymbolTable> BLOCK */
%left '+' '-' OR 
%left '*' '/' AND
%left '!'  
%right UMINUS
%left INC DEC

%%


P : '{' {push(&st,0);symhead=(struct SymbolTable*)malloc(sizeof(struct SymbolTable));constructSymTable(symhead,symtop);symtop=symhead; printf("Three Address Code\n"); }Slist '}'{pop(&st);} { if(flag){printf("\nAccepted\n");printf("The Symbol Table\n");printSymTable();}};

BLOCK : '{' {/*printf("Inside block\n");*/push(&st,0);printf("\n");struct SymbolTable* temp=(struct SymbolTable*)malloc(sizeof(struct SymbolTable));constructSymTable(temp,symtop);symtop=temp;}  Slist '}' { pop(&st); printf("\n");symtop=symtop->prev;} ;

Slist : Slist S | S;//{printf("hello\n");};

S: BLOCK  
| TYPE IDList  ';'
| EXPR ';'
| I '(' B ')' '{' {strcpy($3->istrue,gen_label());strcpy($3->isfalse,gen_label());traversal($3);printf("%s: ",$3->istrue);} Slist {printf("goto %s\n",$1);} '}' {printf("%s:\n",$3->isfalse);} C {printf("%s:\n",$1);}
| W '(' B ')' '{' {strcpy($3->istrue,gen_label());strcpy($3->isfalse,gen_label());traversal($3);strcpy(nxt,$3->isfalse);printf("%s: ",$3->istrue);} Slist {printf("goto %s\n",$1);} '}' {printf("%s:\n",$3->isfalse);}
| W '(' B ')' '{' {strcpy($3->istrue,gen_label());strcpy($3->isfalse,gen_label());traversal($3);printf("%s: ",$3->istrue);} {printf("goto %s\n",$1);} '}' {printf("%s:\n",$3->isfalse);}
| BREAK ';'{printf("goto %s\n",nxt);}
| CONTINUE ';'{printf("goto %s\n",loop);}
;


EXPR: ID '=' E {
              
               if(!isDeclared(symtop,$1)){flag=false;printf("error: %s was not declared in the scope\n",$1);};  
              //  strcpy($$,$1);
                char* idtype = getType(symtop,$1);
                if(strcmp(idtype,$3->type)==0){
                    strcpy(str,$1);
                    strcat(str,"=");
                    strcat(str,$3->addr);
                    printf("%s\n",str);
                }
                else{
                    strcpy(str,$1);
                    strcat(str,"= (");
                    strcat(str,idtype);
                    strcat(str,")");
                    strcat(str,$3->addr);
                    printf("%s\n",str);
                }
       
            } 
      | ID INC {;
            
             strcpy(str,$1);
             strcat(str,"=");
             strcat(str,$1);
             strcat(str,"+1");
             printf("%s\n",str);
            
             if(!isDeclared(symtop,$1)){flag=false;printf("error: %s was not declared in the scope\n",$1);}}
    | ID DEC { 
         
            strcpy(str,$1);
             strcat(str,"=");
             strcat(str,$1);
             strcat(str,"-1");
             printf("%s\n",str);
            
             if(!isDeclared(symtop,$1)){flag=false;printf("error: %s was not declared in the scope\n",$1);}}
    | INC ID {;
            
             strcpy(str,$2);
             strcat(str,"=");
             strcat(str,$2);
             strcat(str,"+1");
             printf("%s\n",str);
            
             if(!isDeclared(symtop,$2)){flag=false;printf("error: %s was not declared in the scope\n",$2);}}
    | DEC ID {;
            
             strcpy(str,$2);
             strcat(str,"=");
             strcat(str,$2);
             strcat(str,"-1");
             printf("%s\n",str);
            
             if(!isDeclared(symtop,$2)){flag=false;printf("error: %s was not declared in the scope\n",$2);}}
    ;

E   :   E '+' E { 

                    $$=(struct tc*)malloc(sizeof(struct tc));
                    strcpy($$->type,typecast($$,$1,"+",$3));   
                }
    |   E '-' E {  
                   $$=(struct tc*)malloc(sizeof(struct tc));
                    strcpy($$->type,typecast($$,$1,"-",$3));     
                }
    |   E '*' E {
                   $$=(struct tc*)malloc(sizeof(struct tc));
                    strcpy($$->type,typecast($$,$1,"*",$3));   
                      
                }
    |   E '/' E {
                   $$=(struct tc*)malloc(sizeof(struct tc));
                    strcpy($$->type,typecast($$,$1,"/",$3));   
                }
    |   '(' E ')' {
                    $$=(struct tc*)malloc(sizeof(struct tc));
                    strcpy($$->addr,$2->addr);
                }
     |   '-' E %prec UMINUS  { 
                              $$=(struct tc*)malloc(sizeof(struct tc));
                              strcpy($$->addr,gen_var());
                              strcpy(str,$$->addr);
                              strcat(str,"=");
                              strcat(str," -");
                              strcat(str,$2->addr);
                              printf("%s\n",str);

                          }


 |    NUM {	 $$=(struct tc*)malloc(sizeof(struct tc));
            strcpy($$->addr,gen_var());
               strcpy(str,$$->addr);
                strcat(str,"=");
                strcat(str,$1);    
                 printf("%s\n",str);  
                   
           }
| FNUM {
    $$=(struct tc*)malloc(sizeof(struct tc));
                 strcpy($$->addr,gen_var());
               strcpy(str,$$->addr);
                strcat(str,"=");
                strcat(str,$1);    
                 printf("%s\n",str); 
}
            
    | ID  {
                 $$=(struct tc*)malloc(sizeof(struct tc));
             	$$->flag=false;
                 strcpy($$->addr,$1); 
                 if(!isDeclared(symtop,$1)){flag=false;printf("error: %s was not declared in the scope\n",$1);}
                 strcpy($$->type,getType(symtop,$1));
            }
     | T ID {
     		$$=(struct tc*)malloc(sizeof(struct tc));
     		$$->flag=$1->flag;
     		 strcpy($$->addr,$2);
     		 strcpy($$->etype,$1->addr);
     		 if(!isDeclared(symtop,$2)){flag=false;printf("error: %s was not declared in the scope\n",$2);}
             strcpy($$->type,getType(symtop,$2));}
      |    INC ID  {
              $$=(struct tc*)malloc(sizeof(struct tc));
             strcpy($$->addr,gen_var());
             strcpy($$->type,getType(symtop,$2));
             strcpy(str,$$->addr);

              strcat(str,"=");
              strcat(str,$2);
              strcat(str,"+1");
              printf("%s\n",str);

              strcpy(str,$2);
              strcat(str,"=");
              strcat(str,$$->addr);
              printf("%s\n",str);
            if(!isDeclared(symtop,$2)){flag=false;printf("error: %s was not declared in the scope\n",$2);}
         }
 |    ID INC {
             $$=(struct tc*)malloc(sizeof(struct tc));
             strcpy($$->addr,gen_var());
             strcpy($$->type,getType(symtop,$1));
             strcpy(str,$$->addr);

              strcat(str,"=");
              strcat(str,$1);
              
              printf("%s\n",str);

              strcpy(str,$1);
              strcat(str,"=");
              strcat(str,$$->addr);
              strcat(str,"+1");
              printf("%s\n",str);
            if(!isDeclared(symtop,$1)){flag=false;printf("error: %s was not declared in the scope\n",$1);}

         }
 |   DEC ID {
            $$=(struct tc*)malloc(sizeof(struct tc));
             strcpy($$->addr,gen_var());
             strcpy($$->type,getType(symtop,$2));
             strcpy(str,$$->addr);

              strcat(str,"=");
              strcat(str,$2);
              strcat(str,"-1");
              printf("%s\n",str);

              strcpy(str,$2);
              strcat(str,"=");
              strcat(str,$$->addr);
              printf("%s\n",str);
            if(!isDeclared(symtop,$2)){flag=false;printf("error: %s was not declared in the scope\n",$2);}
         }
 |   ID DEC  {
             $$=(struct tc*)malloc(sizeof(struct tc));
             strcpy($$->addr,gen_var());
             strcpy($$->type,getType(symtop,$1));
             strcpy(str,$$->addr);

              strcat(str,"=");
              strcat(str,$1);
              
              printf("%s\n",str);

              strcpy(str,$1);
              strcat(str,"=");
              strcat(str,$$->addr);
              strcat(str,"-1");
              printf("%s\n",str);
            if(!isDeclared(symtop,$1)){flag=false;printf("error: %s was not declared in the scope\n",$1);}

         }
         | ID '[' NUM ']' {
      $$=(struct tc*)malloc(sizeof(struct tc));
      char* temp = gen_var();
      strcpy(str,temp);
      strcat(str,"=");
      strcat(str,$3);
      strcat(str,"*");
      int s=w;
      strcat(str,itoa(s));
      printf("%s\n",str);
      strcpy($$->addr,$1);
      strcat($$->addr,"[");
      strcat($$->addr,temp);
      strcat($$->addr,"]");
      if(!isDeclared(symtop,$1)){flag=false;printf("Error: %s was not declared in the scope\n",$1);}
      }
    ;


W : WHILE {
            strcpy($$,gen_label());
            strcpy(loop,$$);
            printf("%s:\n",$$);
          }
    ;

I :
    IF {
      strcpy($$,gen_label());
   }
  ;
C :  ELSE '{' Slist '}'{} | ;

    
B   :    B OR B   {$$= (struct s*)malloc(sizeof(struct s));$$->left=$1;$$->right=$3;strcpy($$->op,"||");}
        |B AND B     {$$= (struct s*)malloc(sizeof(struct s));$$->left=$1;$$->right=$3;strcpy($$->op,"&&");}
        |'!'B         {$$= (struct s*)malloc(sizeof(struct s));$$->left=NULL;$$->right=$2;strcpy($$->op,"!");}
        |ID RELOP ID {
                                    $$= (struct s*)malloc(sizeof(struct s));              
                                    strcpy($$->code,$1);
                                    strcat($$->code ,$2);
                                    strcat($$->code ,$3);
                                    
                                    
                    }
        | ID        {
                                    $$= (struct s*)malloc(sizeof(struct s));              
                                    strcpy($$->code,$1);            
                                    
                    }

    /* |   BOOLTRUE    {
                                    $$= (struct s*)malloc(sizeof(struct s));
                                    strcpy($$->istrue,gen_label());
                                    strcpy($$->isfalse,gen_label());
                                    printf("goto %s\n",$$->istrue);
                    } */
    ;


TYPE : INT {$$= (struct Node*)malloc(sizeof(struct Node));
            
            strcpy(type,"int");
            w=4;
            $$->w=4;
            }
       | FLOAT {$$= (struct Node*)malloc(sizeof(struct Node));
            strcpy(type,"float");
            w=8;
            $$->w=8;
        
            }
        | CHAR {$$= (struct Node*)malloc(sizeof(struct Node));
            strcpy(type,"char");
            w=1;
            $$->w=1;
           
            }
        | BOOL {$$= (struct Node*)malloc(sizeof(struct Node));
            strcpy(type,"bool");
            w=1;
            $$->w=1;
           
            }
        ;

IDList : ID {
        if(check(symtop,$1,type)==1){
            flag=false;
            printf("error:redeclaration of %s\n",$1);
        }
        else if(check(symtop,$1,type)==2){
            flag=false;
            printf("error:conflicting types for %s\n",$1);
        }
        else{
        
        insert(symtop,peek(st),$1,type);
        int x=peek(st);
        pop(&st);
        x = x+w;
        push(&st,x);
        }

}',' IDList | ID {
         if(check(symtop,$1,type)==1){
            flag=false;
            printf("error:redeclaration of %s\n",$1);
        }
        else if(check(symtop,$1,type)==2){
            flag=false;
            printf("error:conflicting types for %s\n",$1);
        }
        else{
        insert(symtop,peek(st),$1,type);
        int x=peek(st);
        pop(&st);
        x = x+w;
        push(&st,x);
        
        }
}
| ID '[' NUM ']' {
     if(check(symtop,$1,type)==1){
        flag=false;
            printf("error: redeclaration of %s\n",$1);
        }
        else if(check(symtop,$1,type)==2){
            flag=false;
            printf("error:conflicting types for %s\n",$1);
        }
        else{
    strcat(type," ");
    strcat (type,"array");
    insert(symtop,peek(st),$1,type);  
    int x=peek(st);
    pop(&st);
    x = x+w*atoi($3);
    push(&st,x); 
        }
    } ','IDList
| ID '=' E {
 if(check(symtop,$1,type)==1){
           flag=false;
            printf("error:redeclaration of %s\n",$1);
        }
        else if(check(symtop,$1,type)==2){
            flag=false;
            printf("error:conflicting types for %s\n",$1);
        }
        else{
   insert(symtop,peek(st),$1,type);
   int x=peek(st);
    pop(&st);
    x = x+w;
    push(&st,x);
    printf("%s=%s\n",$1,$3->addr);
        }
}','IDList
| ID '=' E {
 if(check(symtop,$1,type)==1){
           flag=false;
            printf("error:redeclaration of %s\n",$1);
        }
        else if(check(symtop,$1,type)==2){
            flag=false;
            printf("error:conflicting types for %s\n",$1);
        }
        else{
   insert(symtop,peek(st),$1,type);
   int x=peek(st);
    pop(&st);
    x = x+w;
    push(&st,x);
    printf("%s=%s\n",$1,$3->addr);
        }
}
| ID '[' NUM ']' {
     if(check(symtop,$1,type)==1){
        flag=false;
            printf("error: redeclaration of %s\n",$1);
        }
        else if(check(symtop,$1,type)==2){
            flag=false;
            printf("error:conflicting types for %s\n",$1);
        }
        else{
    strcat(type," ");
    strcat (type,"array");
    insert(symtop,peek(st),$1,type);  
    int x=peek(st);
    pop(&st);
    x = x+w*atoi($3);
    push(&st,x); 
        }
    }
;
T   :   '(' TYPE ')'{
            $$=(struct tc*)malloc(sizeof(struct tc));
            strcpy($$->addr,type);
            $$->flag=true;
        }
    ;


%%

char* gen_var(){
    char *temp = (char*)calloc(20,sizeof(char));
    sprintf(temp,"t%d",idx);
    idx = idx+1;
  
    return temp;
}

char* gen_label(){
    char *temp = (char*)calloc(20,sizeof(char));
    sprintf(temp,"L%d",idx1);
    idx1 = idx1+1;
  
    return temp;
}

int yyerror(char * s){

    printf("Not Accepted:  %s\n",s);

    return 0;
}
bool isDeclared(struct SymbolTable* s,char lexeme[]){
    struct SymbolTable* temp=s;
   //printf("%d\n",s);
    while(temp!=NULL){
        struct Row* h=temp->head;
        for(struct Row* i=h;i!=NULL;i=i->next){
            if(strcmp(i->lexeme,lexeme)==0){
                return true;
            }
        }
        temp=temp->prev;
    }
       return false;
}
char* getType(struct SymbolTable* s,char lexeme[]){
    struct SymbolTable* temp=s;
   //printf("%d\n",s);
    while(temp!=NULL){
        struct Row* h=temp->head;
        for(struct Row* i=h;i!=NULL;i=i->next){
            if(strcmp(i->lexeme,lexeme)==0){
                return i->type;
            }
        }
        
        temp=temp->prev;
    }
    return "error";
}
int  check(struct SymbolTable* s,char lexeme [ ], char type[]){
    struct Row* h=s->head;
    for(struct Row* i=h;i!=NULL;i=i->next){
        if(strcmp(h->lexeme,lexeme)==0){
            if(strcmp(h->type,type)==0)return 1;
            return 2;
        }
    }
    return 0;
 }
 void insert(struct SymbolTable* s,int addr , char lexeme [ ], char type[]){
    

    if(s->head == NULL){
       counter++;
       struct Row* temp=(struct Row*)malloc(sizeof(struct Row));
       if(global==NULL&&head==NULL){
        global= temp;
        head=global;
       }
       else{
        global->next=temp;
        global=temp;
        global->next=NULL;
       }
        
       s->head = global;
       s->head->address = addr;
       strcpy(s->head->lexeme,lexeme);
       strcpy(s->head->type,type);
       s->tail=s->head;
       s->head->next=NULL;
       /* 
       printf("%d\n",counter);
       printf("%#06x %s %s\n",addr,lexeme,type); 
       */
    }
    else{
        struct Row*  newRow = (struct Row*)malloc(sizeof(struct Row));
        newRow->address = addr;
        strcpy(newRow->lexeme,lexeme);
        strcpy(newRow->type,type);
        global->next=newRow;
        global=newRow;
        global->next=NULL;
        s->tail->next = newRow;
        s->tail = newRow;
        s->tail->next=NULL;
        /* printf("%d\n",counter);
        printf("%#06x %s %s\n",addr,lexeme,type); */
    }

} 


void constructSymTable(struct SymbolTable* s,struct SymbolTable* prev){
  //  printf("Inside constructSymTable\n");
    s->prev=prev;
    s->head=NULL;
    s->tail=NULL;
}

void printSymTable(){
    struct Row* p = head;
    while(p!=NULL){
        printf("%#06x %s %s\n",p->address,p->lexeme,p->type);
        p=p->next;
    } 
}

char* itoa(int num){
    int len, i = 0, q = 0, temp = num;
    char* str = (char*) malloc(sizeof(char)*10);
    if(num == 0){
        str[0] = '0';
        return str;
    }
    while(temp > 0){
        int rem = temp%10;
        q = 10*q + rem;
        temp /= 10;
    }
    temp = q;
    while(temp > 0){
        int rem = temp%10;
        str[i] = '0' + rem;
        temp /= 10;
        i++;
    }
    return str;
}

int getSize(struct SymbolTable* s,char var_name[]){
    struct SymbolTable* temp=s;
    while(temp!=NULL){
        struct Row* h=temp->head;
        for(struct Row* i=h;i!=NULL;i=i->next){
            if(strcmp(i->lexeme,var_name)==0){
                if(strcmp(i->type,"int array")==0||strcmp(i->type,"int")==0){return 4;}
                else if (strcmp(i->type,"char array")==0||strcmp(i->type,"char")==0){return 1;}
                else if (strcmp(i->type,"long array")==0||strcmp(i->type,"long")==0){return 4;}
                else if (strcmp(i->type,"float array")==0||strcmp(i->type,"float")==0){return 4;}
                else if(strcmp(i->type,"double array")==0||strcmp(i->type,"double")==0){return 4;}
            }
        }
        temp=temp->prev;
    }
    return -1;
}
void traversal(struct s* node){
    if(node==NULL)return;
    else{
        if(node->left==NULL && node->right==NULL){
            printf("if %s goto %s\n",node->code,node->istrue);
            printf("goto %s\n",node->isfalse);
        }
        else if(strcmp(node->op,"!")==0){
             struct s* r=node->right;
             strcpy(r->istrue,node->isfalse);
             strcpy(r->isfalse,node->istrue);
             traversal(r);
        }
        else if(strcmp(node->op,"||")==0){
            struct s* l=node->left;
            struct s* r=node->right;
            strcpy(l->istrue,node->istrue);
            strcpy(l->isfalse,gen_label());
            strcpy(r->istrue,node->istrue);
            strcpy(r->isfalse,node->isfalse);
            traversal(l);
            printf("%s: ",l->isfalse);
            traversal(r);

        }
        else if(strcmp(node->op,"&&")==0){
            struct s* l=node->left;
            struct s* r=node->right;
            strcpy(l->istrue,gen_label());
            strcpy(l->isfalse,node->isfalse);
            strcpy(r->istrue,node->istrue);
            strcpy(r->isfalse,node->isfalse);
            traversal(l);
            printf("%s: ",l->istrue);
            traversal(r);
        }

    }
}
char* typecast(struct tc* $$,struct tc* $1,char* op,struct tc* $3){
		if(!$1->flag && !$3->flag){
		            if((strcmp($1->type,"double")==0) && strcmp($3->type,"double")==0){
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,$3->addr);
		                printf("%s\n",str);return "double";
		            }
		            else if(strcmp($1->type,"double")==0){
		                strcpy($$->type,"double");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,"(double)");
		                strcat(str,$3->addr);
		                printf("%s\n",str);return "double";
		            }
		            else if(strcmp($3->type,"double")==0){
		                strcpy($$->type,"double");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,"(double)");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,$3->addr);
		                printf("%s\n",str);return "double";
		            }
		            else if(strcmp($1->type,"float")==0 && strcmp($3->type,"float")==0){
		                strcpy($$->type,"float");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,$3->addr);
		                printf("%s\n",str);return "float";

		            }
		            else if(strcmp($1->type,"float")==0){

		                strcpy($$->type,"float");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,"(float)");
		                strcat(str,$3->addr);
		                printf("%s\n",str);return "float";
		            }
		            else if(strcmp($3->type,"float")==0){
		                strcpy($$->type,"float");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,"(float)");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,$3->addr);
		                printf("%s\n",str);
		                return "float";
		            }
		            else if((strcmp($1->type,"long")==0) && (strcmp($3->type,"long")==0)){
		                strcpy($$->type,"long");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,$3->addr);
		                printf("%s\n",str);
		                return "long";

		            }
		            else if(strcmp($1->type,"long")==0){
		                strcpy($$->type,"long");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,"(long)");
		                strcat(str,$3->addr);
		                printf("%s\n",str);
		                return "long";
		            }
		            else if(strcmp($3->type,"long")==0){
		                strcpy($$->type,"long");
		                strcpy($$->addr,gen_var());
		                strcpy(str,$$->addr);
		                strcat(str,"=");
		                strcat(str,"(long)");
		                strcat(str,$1->addr);
		                strcat(str,op);
		                strcat(str,$3->addr);
		                printf("%s\n",str);return "long";
		            }
		            else{
		            strcpy($$->type,"int");
		            strcpy($$->addr,gen_var());
		            strcpy(str,$$->addr);
		            strcat(str,"=");
		            strcat(str,$1->addr);
		            strcat(str,op);
		            strcat(str,$3->addr);
		            printf("%s\n",str); return "int";
		            }
                    }
                    else{
		            strcpy($$->addr,gen_var());
		            strcpy(str,$$->addr);
		            strcat(str,"=");
		            if($1->flag){
		            	strcat(str,"(");
		            	strcat(str,$1->etype);
		            	strcat(str,")");
		            }
		            strcat(str,$1->addr);
		            strcat(str,op);
		            if($3->flag){
		            strcat(str,"(");
		            	strcat(str,$3->etype);
		            	strcat(str,")");
		            }
		             strcat(str,$3->addr);
		             printf("%s\n",str);
		             if($1->flag){return $1->etype;}
		             return $3->etype;
                    }

}


int main(int argc , char* argv[]){

    if(argc>1){
        FILE *fp = fopen(argv[1],"r");

        if(fp)yyin = fp;
    }

    yyparse();
    return 0;
}