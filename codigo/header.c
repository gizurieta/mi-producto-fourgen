#include "a4gl_incl_4glhdr.h"
extern int a4gl_lib_status;
static char *_module_name="header.4gl";
A4GL_FUNCTION int aclfgl_insertar_customer (int n);
void init_global_variables_globals_5ddb(void);
A4GL_FUNCTION int aclfgl_inicializar_buffers_detalle (int n);
A4GL_FUNCTION int aclfgl_ejecutar_zoom_state (int n);
A4GL_FUNCTION int aclfgl_capturar_detalles_interactivo (int n);
A4GL_FUNCTION int aclfgl_procesar_guardado_transaccional (int n);
#define fgldate long
static char const _rcsid[]="$FGLIdent: header.4gl Compiler-1.61  Log:Not Set $";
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




A4GL_FUNCTION int aclfgl_insertar_customer (int _nargs){
void *_blobdata=0;
static char *_functionName = "insertar_customer";

struct BINDING _fbind[1]={ /* 0 print_param_g */
{NULL,0,0,0,0,0,NULL}
};
char *_paramnames[1]={ /* 0 */ /*print_param_g */
0
};
 void *_objData[]={
NULL};
A4GLSTK_pushFunction_v2(_functionName,_paramnames,_nargs,_module_name,4,_objData);
if (_nargs!=0) {A4GL_set_status(-3002,0);A4GL_pop_args(_nargs);A4GLSTK_popFunction_nl(0,4);return -1;}

   init_module_variables();
   /* Print nullify */
   {int _lstatus=a4gl_status;
   A4GL_pop_params_and_save_blobs(_fbind,0,&_blobdata);
   if (_lstatus!=a4gl_status) { A4GL_chk_err(4,_module_name);  }
   }

   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_OPEN_FORM_CMD Line 5 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,5);
   aclfgli_clr_err_flg();

   A4GL_push_char("customer");A4GL_open_form("f_customer");
      ERR_CHK_ERROR  { A4GL_chk_err(5,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_DISPLAY_FORM_CMD Line 6 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,6);
   aclfgli_clr_err_flg();

   A4GL_disp_form("f_customer",-1);
      ERR_CHK_ERROR  { A4GL_chk_err(6,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_CALL_CMD Line 7 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,7);
   aclfgli_clr_err_flg();
   /* done print expr */
   {int _retvars;A4GL_set_status(0,0);
   A4GLSTK_setCurrentLine(_module_name,7);
   _retvars=aclfgl_inicializar_buffers_detalle(0);
   /* pr 1 */
   CHECK_NO_RETURN;
   }
      ERR_CHK_ERROR  { A4GL_chk_err(7,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_INPUT_CMD Line 9 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,9);
   aclfgli_clr_err_flg();
   {
   int _fld_dr= -100;
   int _exec_block= 0;
   char *_fldname;char *_curr_win;int _sf;
   int _attr=-1;
   static struct BINDING ibind[10]={

   {NULL,2,0,0,0,0,NULL},
   {NULL,13,50,0,0,0,NULL},
   {NULL,13,50,0,0,0,NULL},
   {NULL,13,50,0,0,0,NULL},
   {NULL,13,50,0,0,0,NULL},
   {NULL,13,50,0,0,0,NULL},
   {NULL,13,50,0,0,0,NULL},
   {NULL,0,20,0,0,0,NULL},
   {NULL,0,20,0,0,0,NULL},
   {NULL,13,50,0,0,0,NULL}
   };
   char _sio_2[610];
   char _inp_io_type='I';
   char *_sio_kw_2="s_screenio";
   struct s_field_name _fldlist[]={
      {"customer_num",1},
      {"fname",1},
      {"lname",1},
      {"company",1},
      {"address1",1},
      {"address2",1},
      {"city",1},
      {"state",1},
      {"zipcode",1},
      {"phone",1},
      {NULL,0}
   };
   int _forminit=1;
   static struct aclfgl_event_list _sio_evt[]={
   {-90,1,3004,NULL},
   {-90,1,2,NULL},
   {-90,2,3004,NULL},
   {-90,2,2,NULL},
   {-90,3,3004,NULL},
   {-90,3,2,NULL},
   {-90,4,3004,NULL},
   {-90,4,2,NULL},
   {-90,5,3004,NULL},
   {-90,5,2,NULL},
   {-94,6,0,""},
   {0}
   };
   memset(_sio_2,0,sizeof(_sio_2));
   while(_fld_dr!=0){
      if (_fld_dr== -100) {
         /* input by name */

         ibind[0].ptr=&r_customer.customer_num;

         ibind[1].ptr=&r_customer.fname;

         ibind[2].ptr=&r_customer.lname;

         ibind[3].ptr=&r_customer.company;

         ibind[4].ptr=&r_customer.address1;

         ibind[5].ptr=&r_customer.address2;

         ibind[6].ptr=&r_customer.city;

         ibind[7].ptr=&r_customer.state;

         ibind[8].ptr=&r_customer.zipcode;

         ibind[9].ptr=&r_customer.phone;
         _curr_win=A4GL_get_currwin_name();
         SET("s_screenio",&_sio_2,"currform",A4GL_get_curr_form(1));
         if (GET_AS_INT("s_screenio",&_sio_2,"currform")==0) break;
         SET("s_screenio",&_sio_2,"vars",ibind);
         SET("s_screenio",&_sio_2,"attrib",_attr);
         SET("s_screenio",&_sio_2,"novars",10);
         SET("s_screenio",&_sio_2,"help_no",0);
         SET("s_screenio",&_sio_2,"processed_onkey",0);
         SET("s_screenio",&_sio_2,"field_list",0);
         SET("s_screenio",&_sio_2,"current_field_display",A4GL_get_option_value('c'));
         SET("s_screenio",&_sio_2,"currentfield",0);
         SET("s_screenio",&_sio_2,"currentmetrics",0);
         SET("s_screenio",&_sio_2,"mode",2);
         SET("s_screenio",&_sio_2,"nfields",A4GL_gen_field_chars((void ***)GETPTR("s_screenio",&_sio_2,"field_list"),(void *)GET("s_screenio",&_sio_2,"currform"),"customer_num",0,"fname",0,"lname",0,"company",0,"address1",0,"address2",0,"city",0,"state",0,"zipcode",0,"phone",0,NULL));
         if (GET_AS_INT("s_screenio",&_sio_2,"nfields")==-1) break;
         _sf=A4GL_set_fields(&_sio_2); A4GL_debug("_sf=%d",_sf);if(_sf==0) {_fld_dr=0;break;}
         _fld_dr= -1;_exec_block=0;
      } /* end of initialization */
      if (_exec_block==1) {
         A4GL_clr_ignore_error_list();
         /* CMD : E_CMD_IF_CMD Line 11 E_MET_FUNCTION_DEFINITION */
         A4GLSTK_setCurrentLine(_module_name,11);
         aclfgli_clr_err_flg();
         A4GL_push_int(A4GL_fgl_infield(&_sio_2,_inp_io_type,"customer_num",0,NULL,0));
         if (A4GL_pop_bool()) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_CALL_CMD Line 12 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,12);
            aclfgli_clr_err_flg();
            /* done print expr */
            {int _retvars;A4GL_set_status(0,0);
            A4GLSTK_setCurrentLine(_module_name,12);
            _retvars=aclfgl_ejecutar_zoom_state(0);
            {char *_p; _p=A4GL_get_currwin_name(); A4GL_ensure_current_window_is(_curr_win); A4GL_reset_state_for(&_sio_2,_sio_kw_2);  A4GL_ensure_current_window_is(_p);}
            /* pr 1 */
            { /* print_returning */
            static struct BINDING ibind[1]={

            {NULL,2,0,0,0,0,NULL}
            };

            ibind[0].ptr=&r_customer.customer_num;
            CHECK_RETURN_AND_POP(1);
            }
            }
               ERR_CHK_ERROR  { A4GL_chk_err(12,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_DISPLAY_CMD Line 13 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,13);
            aclfgli_clr_err_flg();

            A4GL_push_long(r_customer.customer_num);
            A4GL_disp_fields(1,0xffffffff,"formonly.customer_num",0,NULL);
               ERR_CHK_ERROR  { A4GL_chk_err(13,_module_name); }
         }
      }
      if (_exec_block==2) {
         A4GL_clr_ignore_error_list();
         /* CMD : E_CMD_IF_CMD Line 16 E_MET_FUNCTION_DEFINITION */
         A4GLSTK_setCurrentLine(_module_name,16);
         aclfgli_clr_err_flg();
         A4GL_push_int(A4GL_fgl_infield(&_sio_2,_inp_io_type,"fname",0,NULL,0));
         if (A4GL_pop_bool()) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_CALL_CMD Line 17 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,17);
            aclfgli_clr_err_flg();
            /* done print expr */
            {int _retvars;A4GL_set_status(0,0);
            A4GLSTK_setCurrentLine(_module_name,17);
            _retvars=aclfgl_ejecutar_zoom_state(0);
            {char *_p; _p=A4GL_get_currwin_name(); A4GL_ensure_current_window_is(_curr_win); A4GL_reset_state_for(&_sio_2,_sio_kw_2);  A4GL_ensure_current_window_is(_p);}
            /* pr 1 */
            { /* print_returning */
            static struct BINDING ibind[1]={

            {NULL,13,50,0,0,0,NULL}
            };

            ibind[0].ptr=&r_customer.fname;
            CHECK_RETURN_AND_POP(1);
            }
            }
               ERR_CHK_ERROR  { A4GL_chk_err(17,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_DISPLAY_CMD Line 18 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,18);
            aclfgli_clr_err_flg();

            A4GL_push_variable(&r_customer.fname,0x32000d);
            A4GL_disp_fields(1,0xffffffff,"formonly.fname",0,NULL);
               ERR_CHK_ERROR  { A4GL_chk_err(18,_module_name); }
         }
      }
      if (_exec_block==3) {
         A4GL_clr_ignore_error_list();
         /* CMD : E_CMD_IF_CMD Line 21 E_MET_FUNCTION_DEFINITION */
         A4GLSTK_setCurrentLine(_module_name,21);
         aclfgli_clr_err_flg();
         A4GL_push_int(A4GL_fgl_infield(&_sio_2,_inp_io_type,"lname",0,NULL,0));
         if (A4GL_pop_bool()) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_CALL_CMD Line 22 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,22);
            aclfgli_clr_err_flg();
            /* done print expr */
            {int _retvars;A4GL_set_status(0,0);
            A4GLSTK_setCurrentLine(_module_name,22);
            _retvars=aclfgl_ejecutar_zoom_state(0);
            {char *_p; _p=A4GL_get_currwin_name(); A4GL_ensure_current_window_is(_curr_win); A4GL_reset_state_for(&_sio_2,_sio_kw_2);  A4GL_ensure_current_window_is(_p);}
            /* pr 1 */
            { /* print_returning */
            static struct BINDING ibind[1]={

            {NULL,13,50,0,0,0,NULL}
            };

            ibind[0].ptr=&r_customer.lname;
            CHECK_RETURN_AND_POP(1);
            }
            }
               ERR_CHK_ERROR  { A4GL_chk_err(22,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_DISPLAY_CMD Line 23 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,23);
            aclfgli_clr_err_flg();

            A4GL_push_variable(&r_customer.lname,0x32000d);
            A4GL_disp_fields(1,0xffffffff,"formonly.lname",0,NULL);
               ERR_CHK_ERROR  { A4GL_chk_err(23,_module_name); }
         }
      }
      if (_exec_block==4) {
         A4GL_clr_ignore_error_list();
         /* CMD : E_CMD_IF_CMD Line 26 E_MET_FUNCTION_DEFINITION */
         A4GLSTK_setCurrentLine(_module_name,26);
         aclfgli_clr_err_flg();
         A4GL_push_int(A4GL_fgl_infield(&_sio_2,_inp_io_type,"city",0,NULL,0));
         if (A4GL_pop_bool()) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_CALL_CMD Line 27 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,27);
            aclfgli_clr_err_flg();
            /* done print expr */
            {int _retvars;A4GL_set_status(0,0);
            A4GLSTK_setCurrentLine(_module_name,27);
            _retvars=aclfgl_ejecutar_zoom_state(0);
            {char *_p; _p=A4GL_get_currwin_name(); A4GL_ensure_current_window_is(_curr_win); A4GL_reset_state_for(&_sio_2,_sio_kw_2);  A4GL_ensure_current_window_is(_p);}
            /* pr 1 */
            { /* print_returning */
            static struct BINDING ibind[1]={

            {NULL,13,50,0,0,0,NULL}
            };

            ibind[0].ptr=&r_customer.city;
            CHECK_RETURN_AND_POP(1);
            }
            }
               ERR_CHK_ERROR  { A4GL_chk_err(27,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_DISPLAY_CMD Line 28 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,28);
            aclfgli_clr_err_flg();

            A4GL_push_variable(&r_customer.city,0x32000d);
            A4GL_disp_fields(1,0xffffffff,"formonly.city",0,NULL);
               ERR_CHK_ERROR  { A4GL_chk_err(28,_module_name); }
         }
      }
      if (_exec_block==5) {
         A4GL_clr_ignore_error_list();
         /* CMD : E_CMD_IF_CMD Line 31 E_MET_FUNCTION_DEFINITION */
         A4GLSTK_setCurrentLine(_module_name,31);
         aclfgli_clr_err_flg();
         A4GL_push_int(A4GL_fgl_infield(&_sio_2,_inp_io_type,"state",0,NULL,0));
         if (A4GL_pop_bool()) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_CALL_CMD Line 32 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,32);
            aclfgli_clr_err_flg();
            /* done print expr */
            {int _retvars;A4GL_set_status(0,0);
            A4GLSTK_setCurrentLine(_module_name,32);
            _retvars=aclfgl_ejecutar_zoom_state(0);
            {char *_p; _p=A4GL_get_currwin_name(); A4GL_ensure_current_window_is(_curr_win); A4GL_reset_state_for(&_sio_2,_sio_kw_2);  A4GL_ensure_current_window_is(_p);}
            /* pr 1 */
            { /* print_returning */
            static struct BINDING ibind[1]={

            {NULL,0,20,0,0,0,NULL}
            };

            ibind[0].ptr=&r_customer.state;
            CHECK_RETURN_AND_POP(1);
            }
            }
               ERR_CHK_ERROR  { A4GL_chk_err(32,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_DISPLAY_CMD Line 33 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,33);
            aclfgli_clr_err_flg();

            A4GL_push_variable(&r_customer.state,0x140000);
            A4GL_disp_fields(1,0xffffffff,"formonly.state",0,NULL);
               ERR_CHK_ERROR  { A4GL_chk_err(33,_module_name); }
         }
      }
      if (_exec_block==6) { break; }
      A4GL_ensure_current_window_is(_curr_win);
      _exec_block=A4GL_form_loop_v2(&_sio_2,_forminit,_sio_evt);_forminit=0;
      if (_exec_block>0) _fld_dr=A4GL_get_event_type(_sio_evt,_exec_block); else _fld_dr= -1;
      CONTINUE_BLOCK_1:    ;   /* add_continue */
   }
   END_BLOCK_1:    ;   /* add_continue */
   A4GL_finish_screenio(&_sio_2,_sio_kw_2);
   }
      ERR_CHK_ERROR  { A4GL_chk_err(9,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_IF_CMD Line 37 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,37);
   aclfgli_clr_err_flg();

   A4GL_push_long(int_flag);
   if (A4GL_pop_bool()) {
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_LET_CMD Line 38 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,38);
      aclfgli_clr_err_flg();

      int_flag=0;
         ERR_CHK_ERROR  { A4GL_chk_err(38,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_CLOSE_CMD Line 39 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,39);
      aclfgli_clr_err_flg();

      A4GL_close_form("f_customer");
         ERR_CHK_ERROR  { A4GL_chk_err(39,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_RETURN_CMD Line 40 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,40);
      aclfgli_clr_err_flg();
      A4GLSTK_popFunction_nl(0,40);
      A4GL_copy_back_blobs(_blobdata,0);
      return 0;
   }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_IF_CMD Line 43 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,43);
   aclfgli_clr_err_flg();
   { // FCALL 1
   int _retvars;
   _retvars=aclfgl_capturar_detalles_interactivo(0);
   {
   if (_retvars!= 1 && a4gl_status==0 ) {
   A4GL_set_status(-3001,0);
   A4GL_chk_err(43,_module_name);
   }
   }
   } // FCALL 2
   if (A4GL_pop_bool()) {
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_CALL_CMD Line 44 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,44);
      aclfgli_clr_err_flg();
      /* done print expr */
      {int _retvars;A4GL_set_status(0,0);
      A4GLSTK_setCurrentLine(_module_name,44);
      _retvars=aclfgl_procesar_guardado_transaccional(0);
      /* pr 1 */
      CHECK_NO_RETURN;
      }
         ERR_CHK_ERROR  { A4GL_chk_err(44,_module_name); }
   }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_CLOSE_CMD Line 46 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,46);
   aclfgli_clr_err_flg();

   A4GL_close_form("f_customer");
      ERR_CHK_ERROR  { A4GL_chk_err(46,_module_name); }
   A4GLSTK_popFunction_nl(0,48);
   A4GL_copy_back_blobs(_blobdata,0);
   return 0;
}

/* END OF MODULE */
