#include "a4gl_incl_4glhdr.h"
extern int a4gl_lib_status;
static char *_module_name="test_cloud.4gl";


A4GL_MAIN int main(int argc,char *argv[]);
#define fgldate long
static char const _rcsid[]="$FGLIdent: test_cloud.4gl Compiler-1.61  Log:Not Set $";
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
extern long curr_form ;
extern long curr_hwnd ;
extern char err_file_name [32+1];
extern long err_line_no ;
extern long err_status ;
extern long int_flag ;
extern long quit_flag ;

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

   init_module_variables();
   /* Print nullify */
   A4GLSTK_initFunctionCallStack();
   A4GLSTK_pushFunction_v2(_functionName,_paramnames,_nargs,_module_name,1,_objData);

   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_OPEN_WINDOW_CMD Line 5 E_MET_MAIN_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,5);
   aclfgli_clr_err_flg();
   {
   int _attr=0;
   char *_style=NULL;

   A4GL_push_long(5);A4GL_push_long(10);A4GL_push_long(10);A4GL_push_long(50);A4GL_cr_window("w_modulo",1,255,255,255,255,1,255,255,_attr,NULL /* STYLE */,0 /* TEXT */);
   }
      ERR_CHK_ERROR  { A4GL_chk_err(5,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_DISPLAY_CMD Line 9 E_MET_MAIN_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,9);
   aclfgli_clr_err_flg();
   A4GL_push_char("Conectado Exitosamente a PostgreSQL via Aubit");

   A4GL_push_long(3);

   A4GL_push_long(2);
   A4GL_display_at(1,0xffffffff);
      ERR_CHK_ERROR  { A4GL_chk_err(9,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_DISPLAY_CMD Line 10 E_MET_MAIN_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,10);
   aclfgli_clr_err_flg();
   A4GL_push_char("Procesando Lote de Datos...");

   A4GL_push_long(5);

   A4GL_push_long(2);
   A4GL_display_at(1,0xffffffff);
      ERR_CHK_ERROR  { A4GL_chk_err(10,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_MENU_CMD Line 18 E_MET_MAIN_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,18);
   aclfgli_clr_err_flg();
   {
   void *m_1=0;
   int cmd_no_1= -1; /* n=1 */
      MENU_START_1: ;
      while (cmd_no_1!= -3) {
          if (cmd_no_1==0) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_DISPLAY_CMD Line 15 E_MET_MAIN_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,15);
            aclfgli_clr_err_flg();
            A4GL_push_char("Cargando modulo clientes...");

            A4GL_push_long(7);

            A4GL_push_long(2);
            A4GL_display_at(1,0xffffffff);
               ERR_CHK_ERROR  { A4GL_chk_err(15,_module_name); }
            /* FORCE AROUND MENU LOOP AGAIN */ cmd_no_1= -4;goto MENU_START_1;  /* 1 */
         }
          if (cmd_no_1==1) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_EXT_CMD Line 17 E_MET_MAIN_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,17);
            cmd_no_1= -3;goto MENU_START_1;
            /* FORCE AROUND MENU LOOP AGAIN */ cmd_no_1= -4;goto MENU_START_1;  /* 1 */
         }
          if (cmd_no_1==2) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_EXT_CMD Line 18 E_MET_MAIN_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,18);
            cmd_no_1= -3;goto MENU_START_1;
            /* FORCE AROUND MENU LOOP AGAIN */ cmd_no_1= -4;goto MENU_START_1;  /* 1 */
         }
         if (cmd_no_1== -1) {
            char *_mntitle;
            char *_mnoptiontitle;
            /* PRINT EXPR */
            A4GL_push_char("Menu Principal");
            /* END PRINT EXPR */
            _mntitle=A4GL_char_pop(); /* ... */
            m_1=(void *)A4GL_new_menu_create_with_attr(_mntitle,1,1,2,0,"","","","","");
            free(_mntitle);

            A4GL_add_menu_option(m_1, "Clientes","EMPTY","Administracion de Clientes",0,0);

            A4GL_add_menu_option(m_1, "Salir","EMPTY","Cerrar Aplicacion",0,0);
            A4GL_add_menu_action(m_1, "fgl_exit_menu",2);
            A4GL_finish_create_menu(m_1);
            cmd_no_1= -2;
            continue;
         }
         CONTINUE_BLOCK_1:    ;

         A4GL_ensure_menu_option(0, m_1, "Clientes","EMPTY","Administracion de Clientes",0,0);

         A4GL_ensure_menu_option(1, m_1, "Salir","EMPTY","Cerrar Aplicacion",0,0);
         cmd_no_1=A4GL_menu_loop_v2(m_1,0);
      }
      A4GL_free_menu(m_1);
   }
   END_BLOCK_1:    ;
      ERR_CHK_ERROR  { A4GL_chk_err(18,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_CLOSE_CMD Line 20 E_MET_MAIN_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,20);
   aclfgli_clr_err_flg();

   A4GL_remove_window("w_modulo");
      ERR_CHK_ERROR  { A4GL_chk_err(20,_module_name); }
   A4GLSTK_popFunction_nl(0, 22);
   A4GL_fgl_end_4gl_0();
   return 0;
}
/* END OF MODULE */
