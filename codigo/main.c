#include "a4gl_incl_4glhdr.h"
extern int a4gl_lib_status;
static char *_module_name="main.4gl";


A4GL_MAIN int main(int argc,char *argv[]);
A4GL_FUNCTION int aclfgl_menu_customer (int n);
void init_global_variables_globals_5ddb(void);
A4GL_FUNCTION int aclfgl_insertar_customer (int n);
A4GL_FUNCTION int aclfgl_consultar_customer (int n);
#define fgldate long
static char const _rcsid[]="$FGLIdent: main.4gl Compiler-1.61  Log:Not Set $";
static void a4gl_show_compiled_version(void) {
printf("Log: Not Set\n");
printf("Aubit4GL Version: 1.6.1\n");
exit(0);
}

static const char *_CompileTimeSQLType="pg8";
static const struct sDependantTable _dependantTables[]= {
  {0,0}
};

extern struct {
   long sqlcode ;
   char sqlerrm [72+1];
   char sqlerrp [8+1];
   long sqlerrd[6] ;
   char sqlawarn [8+1];
   char sqlstate [9+1];
} a4gl_sqlca;
extern long a4gl_status ;
extern long aiplib_status ;
struct S_dynelem_arr_detalles {
   long item_num ;
   long order_num ;
   long stock_num ;
   char manu_code [20+1];
   long cantidad ;
   fgldecimal total_price ;
};
typedef struct S_dynelem_arr_detalles _dynelem_arr_detalles;
extern  _dynelem_arr_detalles *arr_detalles;
extern long curr_form ;
extern long curr_hwnd ;
extern char err_file_name [32+1];
extern long err_line_no ;
extern long err_status ;
extern long g_int_flag ;
extern long g_status ;
extern long int_flag ;
extern long quit_flag ;
extern struct {
   long customer_num ;
   fglvarchar fname [50+1];
   fglvarchar lname [50+1];
   fglvarchar company [50+1];
   fglvarchar address1 [50+1];
   fglvarchar address2 [50+1];
   fglvarchar city [50+1];
   char state [20+1];
   char zipcode [20+1];
   fglvarchar phone [50+1];
} r_customer;

static int _done_init_module_variables=1;
A4GL_INTERNAL_FUNCTION static void init_module_variables(void) {
 static void *_objData[]={
NULL};
   if (_done_init_module_variables==0) return;
   _done_init_module_variables=0;
   A4GL_register_module_objects(_module_name, _objData);
   A4GL_check_version(_module_name,"1.6",1);
   A4GL_check_dependant_tables(_module_name, _CompileTimeSQLType, _dependantTables);
   /* Print nullify */
   // Initialise the current global variables
   // No global variables in use
   // Initialise any other global variables
   init_global_variables_globals_5ddb();
}




A4GL_MAIN int main(int argc,char *argv[]) {
char *_paramnames[1]={""};
void *_blobdata=0;
int _nargs=0;
static char *_functionName = "MAIN";
    void *_objData[]={
   NULL};
   A4GLSTK_setCurrentLine(0,0);
   if (A4GL_fgl_start(argc,argv)) {a4gl_show_compiled_version();}
   aclfgli_clr_err_flg();
   {char *_s; char *_sqltype=NULL;
   A4GL_push_char("pais_legacy");
   _s=A4GL_char_pop();A4GL_trim(_s);
   A4GL_init_connection_with_sqltype(_s, _sqltype);
   free(_s);
   if (_sqltype) free(_sqltype);
   }
      ERR_CHK_SQLERROR  { A4GL_chk_err(4,_module_name); }
      ERR_CHK_ERROR  { A4GL_chk_err(4,_module_name); }
   if (a4gl_sqlca.sqlcode<0) A4GL_chk_err(0,_module_name);

   init_module_variables();
   /* Print nullify */
   A4GLSTK_initFunctionCallStack();
   A4GLSTK_pushFunction_v2(_functionName,_paramnames,_nargs,_module_name,4,_objData);

   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_DEFER_CMD Line 5 E_MET_MAIN_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,5);
   A4GL_def_int();
      ERR_CHK_ERROR  { A4GL_chk_err(5,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_CALL_CMD Line 6 E_MET_MAIN_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,6);
   aclfgli_clr_err_flg();
   /* done print expr */
   {int _retvars;A4GL_set_status(0,0);
   A4GLSTK_setCurrentLine(_module_name,6);
   _retvars=aclfgl_menu_customer(0);
   /* pr 1 */
   CHECK_NO_RETURN;
   }
      ERR_CHK_ERROR  { A4GL_chk_err(6,_module_name); }
   A4GLSTK_popFunction_nl(0, 8);
   A4GL_fgl_end_4gl_0();
   return 0;
}



A4GL_FUNCTION int aclfgl_menu_customer (int _nargs){
void *_blobdata=0;
static char *_functionName = "menu_customer";

struct BINDING _fbind[1]={ /* 0 print_param_g */
{NULL,0,0,0,0,0,NULL}
};
char *_paramnames[1]={ /* 0 */ /*print_param_g */
0
};
 void *_objData[]={
NULL};
A4GLSTK_pushFunction_v2(_functionName,_paramnames,_nargs,_module_name,9,_objData);
if (_nargs!=0) {A4GL_set_status(-3002,0);A4GL_pop_args(_nargs);A4GLSTK_popFunction_nl(0,9);return -1;}

   init_module_variables();
   /* Print nullify */
   {int _lstatus=a4gl_status;
   A4GL_pop_params_and_save_blobs(_fbind,0,&_blobdata);
   if (_lstatus!=a4gl_status) { A4GL_chk_err(9,_module_name);  }
   }

   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_MENU_CMD Line 17 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,17);
   aclfgli_clr_err_flg();
   {
   void *m_1=0;
   int cmd_no_1= -1; /* n=1 */
      MENU_START_1: ;
      while (cmd_no_1!= -3) {
          if (cmd_no_1==0) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_CALL_CMD Line 12 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,12);
            aclfgli_clr_err_flg();
            /* done print expr */
            {int _retvars;A4GL_set_status(0,0);
            A4GLSTK_setCurrentLine(_module_name,12);
            _retvars=aclfgl_insertar_customer(0);
            /* pr 1 */
            CHECK_NO_RETURN;
            }
               ERR_CHK_ERROR  { A4GL_chk_err(12,_module_name); }
            /* FORCE AROUND MENU LOOP AGAIN */ cmd_no_1= -4;goto MENU_START_1;  /* 1 */
         }
          if (cmd_no_1==1) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_CALL_CMD Line 14 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,14);
            aclfgli_clr_err_flg();
            /* done print expr */
            {int _retvars;A4GL_set_status(0,0);
            A4GLSTK_setCurrentLine(_module_name,14);
            _retvars=aclfgl_consultar_customer(0);
            /* pr 1 */
            CHECK_NO_RETURN;
            }
               ERR_CHK_ERROR  { A4GL_chk_err(14,_module_name); }
            /* FORCE AROUND MENU LOOP AGAIN */ cmd_no_1= -4;goto MENU_START_1;  /* 1 */
         }
          if (cmd_no_1==2) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_EXT_CMD Line 14 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,14);
            cmd_no_1= -3;goto MENU_START_1;
            /* FORCE AROUND MENU LOOP AGAIN */ cmd_no_1= -4;goto MENU_START_1;  /* 1 */
         }
          if (cmd_no_1==3) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_EXT_CMD Line 17 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,17);
            cmd_no_1= -3;goto MENU_START_1;
            /* FORCE AROUND MENU LOOP AGAIN */ cmd_no_1= -4;goto MENU_START_1;  /* 1 */
         }
         if (cmd_no_1== -1) {
            char *_mntitle;
            char *_mnoptiontitle;
            /* PRINT EXPR */
            A4GL_push_char(" MANTENIMIENTO DE CUSTOMER ");
            /* END PRINT EXPR */
            _mntitle=A4GL_char_pop(); /* ... */
            m_1=(void *)A4GL_new_menu_create_with_attr(_mntitle,1,1,2,0,"","","","","");
            free(_mntitle);

            A4GL_add_menu_option(m_1, "Agregar","EMPTY","Insertar nuevo registro",0,0);

            A4GL_add_menu_option(m_1, "Consultar","EMPTY","Buscar Maestro y Vistas Vinculadas",0,0);

            A4GL_add_menu_option(m_1, "Salir","EMPTY","Regresar al menu anterior",0,0);
            A4GL_add_menu_action(m_1, "fgl_exit_menu",3);
            A4GL_finish_create_menu(m_1);
            cmd_no_1= -2;
            continue;
         }
         CONTINUE_BLOCK_1:    ;

         A4GL_ensure_menu_option(0, m_1, "Agregar","EMPTY","Insertar nuevo registro",0,0);

         A4GL_ensure_menu_option(1, m_1, "Consultar","EMPTY","Buscar Maestro y Vistas Vinculadas",0,0);

         A4GL_ensure_menu_option(2, m_1, "Salir","EMPTY","Regresar al menu anterior",0,0);
         cmd_no_1=A4GL_menu_loop_v2(m_1,0);
      }
      A4GL_free_menu(m_1);
   }
   END_BLOCK_1:    ;
      ERR_CHK_ERROR  { A4GL_chk_err(17,_module_name); }
   A4GLSTK_popFunction_nl(0,19);
   A4GL_copy_back_blobs(_blobdata,0);
   return 0;
}

/* END OF MODULE */
