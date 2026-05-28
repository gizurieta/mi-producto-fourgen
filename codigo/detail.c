#include "a4gl_incl_4glhdr.h"
extern int a4gl_lib_status;
static char *_module_name="detail.4gl";
A4GL_FUNCTION int aclfgl_inicializar_buffers_detalle (int n);
A4GL_FUNCTION int aclfgl_refrescar_vista_vinculada (int n);
A4GL_FUNCTION int aclfgl_capturar_detalles_interactivo (int n);
A4GL_FUNCTION int aclfgl_procesar_guardado_transaccional (int n);
void init_global_variables_globals_5ddb(void);
#define fgldate long
static char const _rcsid[]="$FGLIdent: detail.4gl Compiler-1.61  Log:Not Set $";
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




A4GL_FUNCTION int aclfgl_inicializar_buffers_detalle (int _nargs){
void *_blobdata=0;
static char *_functionName = "inicializar_buffers_detalle";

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
   /* CMD : E_CMD_CALL_CMD Line 5 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,5);
   aclfgli_clr_err_flg();
   {
         int _retvars;
   A4GLSTK_setCurrentLine(_module_name,5);
   A4GL_set_status(0,0); /*2*/ _retvars=A4GL_call_dynarr_function_i(&arr_detalles,0,0,0,sizeof(_dynelem_arr_detalles),"clear",0);
   /* pr 1 */
   CHECK_NO_RETURN;
   }
      ERR_CHK_ERROR  { A4GL_chk_err(5,_module_name); }
   A4GLSTK_popFunction_nl(0,7);
   A4GL_copy_back_blobs(_blobdata,0);
   return 0;
}




A4GL_FUNCTION int aclfgl_refrescar_vista_vinculada (int _nargs){
void *_blobdata=0;
static char *_functionName = "refrescar_vista_vinculada";
long p_id ;
struct {
   long item_num ;
   long order_num ;
   long stock_num ;
   char manu_code [20+1];
   long cantidad ;
   fgldecimal total_price ;
} r_linea;

struct BINDING _fbind[1]={ /* 1 print_param_g */
{NULL,2,0,0,0,0,NULL}
};
char *_paramnames[2]={ /* 1 */ /*print_param_g */
  "p_id",
0
};

_fbind[0].ptr= &p_id;
 void *_objData[]={
NULL};
A4GLSTK_pushFunction_v2(_functionName,_paramnames,_nargs,_module_name,8,_objData);
if (_nargs!=1) {A4GL_set_status(-3002,0);A4GL_pop_args(_nargs);A4GLSTK_popFunction_nl(0,8);return -1;}

   init_module_variables();
   /* Print nullify */
   p_id=0;
   r_linea.item_num=0;
   r_linea.order_num=0;
   r_linea.stock_num=0;
   A4GL_setnull(0,&r_linea.manu_code,0x14); /*1 */
   r_linea.cantidad=0;
   A4GL_setnull(5,&r_linea.total_price,0x1002); /*1 */
   {int _lstatus=a4gl_status;
   A4GL_pop_params_and_save_blobs(_fbind,1,&_blobdata);
   if (_lstatus!=a4gl_status) { A4GL_chk_err(8,_module_name);  }
   }

   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_DECLARE_CMD Line 18 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,18);
   aclfgli_clr_err_flg();
   {
   char *_sql;
   static struct BINDING ibind[1]={

   {NULL,2,0,0,0,0,NULL}
   };

   ibind[0].ptr=&p_id;
   _sql="SELECT item_num,   order_num,   stock_num,   manu_code,   cantidad,   total_price  FROM items WHERE order_num=? ";
   A4GL_declare_cursor(0,A4GL_prepare_select(ibind,1,NULL,0,_sql,_module_name,18,0,0),0,A4GL_get_ident("detail","cur_linked","detail_cur_linked"));
   }
      ERR_CHK_SQLERROR  { A4GL_chk_err(18,_module_name); }
      ERR_CHK_ERROR  { A4GL_chk_err(18,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_CALL_CMD Line 22 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,22);
   aclfgli_clr_err_flg();
   {
         int _retvars;
   A4GLSTK_setCurrentLine(_module_name,22);
   A4GL_set_status(0,0); /*2*/ _retvars=A4GL_call_dynarr_function_i(&arr_detalles,0,0,0,sizeof(_dynelem_arr_detalles),"clear",0);
   /* pr 1 */
   CHECK_NO_RETURN;
   }
      ERR_CHK_ERROR  { A4GL_chk_err(22,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_OPEN_CURSOR_CMD Line 23 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,23);
   aclfgli_clr_err_flg();
   A4GL_open_cursor(A4GL_get_ident("detail","cur_linked","detail_cur_linked"),0,0);
      ERR_CHK_SQLERROR  { A4GL_chk_err(23,_module_name); }
      ERR_CHK_ERROR  { A4GL_chk_err(23,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_WHILE_CMD Line 24 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,24);
   aclfgli_clr_err_flg();
   while (1==1) {
      A4GL_push_long(1);
      if (!(A4GL_pop_bool())) break;
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_FETCH_CMD Line 25 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,25);
      aclfgli_clr_err_flg();
      {
      static struct BINDING obind[6]={

      {NULL,2,0,0,0,0,NULL},
      {NULL,2,0,0,0,0,NULL},
      {NULL,2,0,0,0,0,NULL},
      {NULL,0,20,0,0,0,NULL},
      {NULL,2,0,0,0,0,NULL},
      {NULL,5,4098,0,0,0,NULL}
      };

      obind[0].ptr= & r_linea.item_num;

      obind[1].ptr= & r_linea.order_num;

      obind[2].ptr= & r_linea.stock_num;

      obind[3].ptr= & r_linea.manu_code;

      obind[4].ptr= & r_linea.cantidad;

      obind[5].ptr= & r_linea.total_price;
      A4GL_fetch_cursor(A4GL_get_ident("detail","cur_linked","detail_cur_linked"),2,1,6,obind);
      }
         ERR_CHK_SQLERROR  { A4GL_chk_err(25,_module_name); }
         ERR_CHK_ERROR  { A4GL_chk_err(25,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_IF_CMD Line 26 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,26);
      aclfgli_clr_err_flg();

      A4GL_push_long(a4gl_status);
      A4GL_push_long(100);
      A4GL_pushop(OP_EQUAL);
      if (A4GL_pop_bool()) {
         A4GL_clr_ignore_error_list();
         /* CMD : E_CMD_EXT_CMD Line 27 E_MET_FUNCTION_DEFINITION */
         A4GLSTK_setCurrentLine(_module_name,27);
         goto END_BLOCK_1;
      }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_CALL_CMD Line 29 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,29);
      aclfgli_clr_err_flg();
      {
            int _retvars;
      A4GLSTK_setCurrentLine(_module_name,29);
      A4GL_set_status(0,0); /*2*/ _retvars=A4GL_call_dynarr_function_i(&arr_detalles,0,0,0,sizeof(_dynelem_arr_detalles),"appendelement",0);
      /* pr 1 */
      CHECK_NO_RETURN;
      }
         ERR_CHK_ERROR  { A4GL_chk_err(29,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_LET_CMD Line 30 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,30);
      aclfgli_clr_err_flg();

      A4GL_push_long(r_linea.item_num);

      A4GL_push_long(r_linea.order_num);

      A4GL_push_long(r_linea.stock_num);

      A4GL_push_variable(&r_linea.manu_code,0x140000);

      A4GL_push_long(r_linea.cantidad);

      A4GL_push_variable(&r_linea.total_price,0x10020005);
      {
      static struct BINDING obind[6]={

      {NULL,2,0,0,0,0,NULL},
      {NULL,2,0,0,0,0,NULL},
      {NULL,2,0,0,0,0,NULL},
      {NULL,0,20,0,0,0,NULL},
      {NULL,2,0,0,0,0,NULL},
      {NULL,5,4098,0,0,0,NULL}
      };

      obind[0].ptr= & arr_detalles[(A4GL_bounds_check(A4GL_call_dynarr_function_i_as_int(&arr_detalles,0,0,0,sizeof(_dynelem_arr_detalles),"getlength",0)-1,-1))].item_num;

      obind[1].ptr= & arr_detalles[(A4GL_bounds_check(A4GL_call_dynarr_function_i_as_int(&arr_detalles,0,0,0,sizeof(_dynelem_arr_detalles),"getlength",0)-1,-1))].order_num;

      obind[2].ptr= & arr_detalles[(A4GL_bounds_check(A4GL_call_dynarr_function_i_as_int(&arr_detalles,0,0,0,sizeof(_dynelem_arr_detalles),"getlength",0)-1,-1))].stock_num;

      obind[3].ptr= & arr_detalles[(A4GL_bounds_check(A4GL_call_dynarr_function_i_as_int(&arr_detalles,0,0,0,sizeof(_dynelem_arr_detalles),"getlength",0)-1,-1))].manu_code;

      obind[4].ptr= & arr_detalles[(A4GL_bounds_check(A4GL_call_dynarr_function_i_as_int(&arr_detalles,0,0,0,sizeof(_dynelem_arr_detalles),"getlength",0)-1,-1))].cantidad;

      obind[5].ptr= & arr_detalles[(A4GL_bounds_check(A4GL_call_dynarr_function_i_as_int(&arr_detalles,0,0,0,sizeof(_dynelem_arr_detalles),"getlength",0)-1,-1))].total_price;
      A4GL_pop_params(obind,6);
      }
         ERR_CHK_ERROR  { A4GL_chk_err(30,_module_name); }
      CONTINUE_BLOCK_1:    ;
   }
   END_BLOCK_1:    ;
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_CLOSE_SQL_CMD Line 32 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,32);
   aclfgli_clr_err_flg();
   A4GL_close_cursor(A4GL_get_ident("detail","cur_linked","detail_cur_linked"),1);
      ERR_CHK_SQLERROR  { A4GL_chk_err(32,_module_name); }
      ERR_CHK_ERROR  { A4GL_chk_err(32,_module_name); }
   A4GLSTK_popFunction_nl(0,34);
   A4GL_copy_back_blobs(_blobdata,0);
   return 0;
}




A4GL_FUNCTION int aclfgl_capturar_detalles_interactivo (int _nargs){
void *_blobdata=0;
static char *_functionName = "capturar_detalles_interactivo";
long l_row ;

struct BINDING _fbind[1]={ /* 0 print_param_g */
{NULL,0,0,0,0,0,NULL}
};
char *_paramnames[1]={ /* 0 */ /*print_param_g */
0
};
 void *_objData[]={
NULL};
A4GLSTK_pushFunction_v2(_functionName,_paramnames,_nargs,_module_name,35,_objData);
if (_nargs!=0) {A4GL_set_status(-3002,0);A4GL_pop_args(_nargs);A4GLSTK_popFunction_nl(0,35);return -1;}

   init_module_variables();
   /* Print nullify */
   l_row=0;
   {int _lstatus=a4gl_status;
   A4GL_pop_params_and_save_blobs(_fbind,0,&_blobdata);
   if (_lstatus!=a4gl_status) { A4GL_chk_err(35,_module_name);  }
   }

   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_INPUT_ARRAY_CMD Line 37 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,37);
   aclfgli_clr_err_flg();
   {
      int _attr=-1;
      char _currAttr[256];
      void *_fldlist=NULL; /* We dont use this for Input Array - but it may be required for get_fldbuf */
      int _fld_dr= -100;int _exec_block= 0;
      char *_fldname;char *_curr_win;
      int _forminit=1;int _tmp_int=0;
      char _sio_2[706];char _inp_io_type='A';char *_sio_kw_2="s_inp_arr";
      static struct aclfgl_event_list _sio_evt[]={
      {-14,1,0,NULL},
      {-94,2,0,""},
      {0}
      };
      static struct BINDING obind[6]={
      {NULL,2,0,0,0,0,NULL}, /* 1 */
      {NULL,2,0,0,0,0,NULL}, /* 1 */
      {NULL,2,0,0,0,0,NULL}, /* 1 */
      {NULL,0,20,0,0,0,NULL}, /* 1 */
      {NULL,2,0,0,0,0,NULL}, /* 1 */
      {NULL,5,4098,0,0,0,NULL}, /* 1 */
      };

      obind[0].ptr= &arr_detalles[(A4GL_bounds_check(1-1,-1))].item_num;

      obind[1].ptr= &arr_detalles[(A4GL_bounds_check(1-1,-1))].order_num;

      obind[2].ptr= &arr_detalles[(A4GL_bounds_check(1-1,-1))].stock_num;

      obind[3].ptr= &arr_detalles[(A4GL_bounds_check(1-1,-1))].manu_code;

      obind[4].ptr= &arr_detalles[(A4GL_bounds_check(1-1,-1))].cantidad;

      obind[5].ptr= &arr_detalles[(A4GL_bounds_check(1-1,-1))].total_price;
      memset(_sio_2,0,sizeof(_sio_2));
      while (_fld_dr!=0) {
         if (_exec_block==0) {
            _curr_win=A4GL_get_currwin_name();
            SET("s_inp_arr",_sio_2,"no_arr",A4GL_get_count());
            SET("s_inp_arr",_sio_2,"binding",obind);
            SET("s_inp_arr",_sio_2,"nbind",6);
            SET("s_inp_arr",_sio_2,"srec",0);
            SET("s_inp_arr",_sio_2,"scr_dim",0);
            SET("s_inp_arr",_sio_2,"help_no",0);

            SET("s_inp_arr",_sio_2,"arr_elemsize",sizeof(arr_detalles[0]));

            SET("s_inp_arr",_sio_2,"arr_size",sizeof(arr_detalles)/sizeof(arr_detalles[0]));
            SET("s_inp_arr",_sio_2,"currform",A4GL_get_curr_form(1));
            SET("s_inp_arr",_sio_2,"inp_flags",0);
            if (GET_AS_INT("s_inp_arr",_sio_2,"currform")==0) break;
            SET("s_inp_arr",_sio_2,"currentfield",0);
            SET("s_inp_arr",_sio_2,"start_slice",-1);
            SET("s_inp_arr",_sio_2,"end_slice",-1);
            SET("s_inp_arr",_sio_2,"mode",2);
            SET("s_inp_arr",&_sio_2,"current_field_display",A4GL_get_option_value('c'));
            SET("s_inp_arr",_sio_2,"curr_display",A4GL_get_option_value('R'));
            SET("s_inp_arr",_sio_2,"count",-1);
            SET("s_inp_arr",_sio_2,"maxcount",-1);
            SET("s_inp_arr",_sio_2,"allow_insert",1);
            SET("s_inp_arr",_sio_2,"allow_delete",1);

            SET("s_inp_arr",_sio_2,"nfields",A4GL_gen_field_chars((void ***)GETPTR("s_inp_arr",_sio_2,"field_list"),(void *)GET("s_inp_arr",_sio_2,"currform"),A4GL_add_dot_star("s_detalles"),NULL,0));
            _fld_dr= -1;
            _exec_block=-1;
            ERR_CHK_ERROR { break;}
            continue;
            {char *_p; _p=A4GL_get_currwin_name(); A4GL_ensure_current_window_is(_curr_win); A4GL_reset_state_for(&_sio_2,_sio_kw_2);  A4GL_ensure_current_window_is(_p);}
         } /* end of initialization */
         if (_exec_block==1) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_LET_CMD Line 39 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,39);
            aclfgli_clr_err_flg();
            {
                  int _retvars;
            A4GL_set_status(0,0); /*1*/ _retvars=A4GL_call_dynarr_function_i(&arr_detalles,0,0,0,sizeof(_dynelem_arr_detalles),"getcurrentrow",0);
                  if (_retvars!=1) {
                      A4GL_set_status(-3001,0);
                      A4GL_chk_err(37,"detail");
                      A4GL_pop_args(_retvars);
                      A4GL_push_null(2,0);
                  }
            }

            A4GL_pop_var2(&l_row,2,0);
               ERR_CHK_ERROR  { A4GL_chk_err(39,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_LET_CMD Line 40 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,40);
            aclfgli_clr_err_flg();
            {
                  int _retvars;
            A4GL_set_status(0,0); /*1*/ _retvars=A4GL_call_dynarr_function_i(&arr_detalles,0,0,0,sizeof(_dynelem_arr_detalles),"getlength",0);
                  if (_retvars!=1) {
                      A4GL_set_status(-3001,0);
                      A4GL_chk_err(40,"detail");
                      A4GL_pop_args(_retvars);
                      A4GL_push_null(2,0);
                  }
            }
            A4GL_push_long(1);
            A4GL_pushop(OP_ADD);

            A4GL_pop_var2(&arr_detalles[(A4GL_bounds_check(l_row-1,-1))].item_num,2,0);
               ERR_CHK_ERROR  { A4GL_chk_err(40,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_LET_CMD Line 41 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,41);
            aclfgli_clr_err_flg();

            arr_detalles[(A4GL_bounds_check(l_row-1,-1))].order_num=r_customer.customer_num;
               ERR_CHK_ERROR  { A4GL_chk_err(41,_module_name); }
            _fld_dr= -1;_exec_block= -1;
         }
         if (_exec_block==2) { break; }
         A4GL_ensure_current_window_is(_curr_win);

         _exec_block= A4GL_inp_arr_v2(&_sio_2,1,"s_detalles",_attr,_forminit,_sio_evt);_forminit=0;
         if (_exec_block>0) _fld_dr=A4GL_get_event_type(_sio_evt,_exec_block); else _fld_dr= -1;
         CONTINUE_BLOCK_2:    ;   /* add_continue */
      }
      END_BLOCK_2:    ;   /* add_continue */
      A4GL_finish_screenio(&_sio_2,_sio_kw_2);
   }
      ERR_CHK_ERROR  { A4GL_chk_err(37,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_IF_CMD Line 43 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,43);
   aclfgli_clr_err_flg();

   A4GL_push_long(int_flag);
   if (A4GL_pop_bool()) {
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_LET_CMD Line 44 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,44);
      aclfgli_clr_err_flg();

      int_flag=0;
         ERR_CHK_ERROR  { A4GL_chk_err(44,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_RETURN_CMD Line 45 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,45);
      aclfgli_clr_err_flg();
      A4GL_push_long(0);
      A4GLSTK_popFunction_nl(1,45);
      A4GL_copy_back_blobs(_blobdata,1);
      return 1;
   }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_RETURN_CMD Line 47 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,47);
   aclfgli_clr_err_flg();
   A4GL_push_long(1);
   A4GLSTK_popFunction_nl(1,47);
   A4GL_copy_back_blobs(_blobdata,1);
   return 1;
   A4GLSTK_popFunction_nl(0,49);
   A4GL_copy_back_blobs(_blobdata,0);
   return 0;
}




A4GL_FUNCTION int aclfgl_procesar_guardado_transaccional (int _nargs){
void *_blobdata=0;
static char *_functionName = "procesar_guardado_transaccional";
long i ;
struct {
   long item_num ;
   long order_num ;
   long stock_num ;
   char manu_code [20+1];
   long cantidad ;
   fgldecimal total_price ;
} r_linea;

struct BINDING _fbind[1]={ /* 0 print_param_g */
{NULL,0,0,0,0,0,NULL}
};
char *_paramnames[1]={ /* 0 */ /*print_param_g */
0
};
 void *_objData[]={
NULL};
A4GLSTK_pushFunction_v2(_functionName,_paramnames,_nargs,_module_name,50,_objData);
if (_nargs!=0) {A4GL_set_status(-3002,0);A4GL_pop_args(_nargs);A4GLSTK_popFunction_nl(0,50);return -1;}

   init_module_variables();
   /* Print nullify */
   i=0;
   r_linea.item_num=0;
   r_linea.order_num=0;
   r_linea.stock_num=0;
   A4GL_setnull(0,&r_linea.manu_code,0x14); /*1 */
   r_linea.cantidad=0;
   A4GL_setnull(5,&r_linea.total_price,0x1002); /*1 */
   {int _lstatus=a4gl_status;
   A4GL_pop_params_and_save_blobs(_fbind,0,&_blobdata);
   if (_lstatus!=a4gl_status) { A4GL_chk_err(50,_module_name);  }
   }

   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_SQL_TRANSACT_CMD Line 60 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,60);
   aclfgli_clr_err_flg();
   A4GLSQL_commit_rollback(-1);
      ERR_CHK_SQLERROR  { A4GL_chk_err(60,_module_name); }
      ERR_CHK_ERROR  { A4GL_chk_err(60,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_DELETE_CMD Line 61 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,61);
   aclfgli_clr_err_flg();
   {
   static struct BINDING ibind[1]={

   {NULL,2,0,0,0,0,NULL}
   };

   ibind[0].ptr=&r_customer.customer_num;
   A4GL_execute_implicit_sql(A4GL_prepare_select(ibind,1,0,0,"DELETE FROM items WHERE order_num=? ",_module_name,61,0,0),1,0,0);
   }
      ERR_CHK_SQLERROR  { A4GL_chk_err(61,_module_name); }
      ERR_CHK_ERROR  { A4GL_chk_err(61,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_FOR_CMD Line 62 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,62);
   aclfgli_clr_err_flg();
   {
      int _s=1;
      int _e;
      int _step=1; /* ... */
      i=_s;
      while (1) {
         {
               int _retvars;
         A4GL_set_status(0,0); /*1*/ _retvars=A4GL_call_dynarr_function_i(&arr_detalles,0,0,0,sizeof(_dynelem_arr_detalles),"getlength",0);
               if (_retvars!=1) {
                   A4GL_set_status(-3001,0);
                   A4GL_chk_err(62,"detail");
                   A4GL_pop_args(_retvars);
                   A4GL_push_null(2,0);
               }
         }
         _e=A4GL_pop_long();
           if (i>_e) break;
         A4GL_clr_ignore_error_list();
         /* CMD : E_CMD_LET_CMD Line 63 E_MET_FUNCTION_DEFINITION */
         A4GLSTK_setCurrentLine(_module_name,63);
         aclfgli_clr_err_flg();

         A4GL_push_long(arr_detalles[(A4GL_bounds_check(i-1,-1))].item_num);

         A4GL_push_long(arr_detalles[(A4GL_bounds_check(i-1,-1))].order_num);

         A4GL_push_long(arr_detalles[(A4GL_bounds_check(i-1,-1))].stock_num);

         A4GL_push_variable(&arr_detalles[(A4GL_bounds_check(i-1,-1))].manu_code,0x140000);

         A4GL_push_long(arr_detalles[(A4GL_bounds_check(i-1,-1))].cantidad);

         A4GL_push_variable(&arr_detalles[(A4GL_bounds_check(i-1,-1))].total_price,0x10020005);
         {
         static struct BINDING obind[6]={

         {NULL,2,0,0,0,0,NULL},
         {NULL,2,0,0,0,0,NULL},
         {NULL,2,0,0,0,0,NULL},
         {NULL,0,20,0,0,0,NULL},
         {NULL,2,0,0,0,0,NULL},
         {NULL,5,4098,0,0,0,NULL}
         };

         obind[0].ptr= & r_linea.item_num;

         obind[1].ptr= & r_linea.order_num;

         obind[2].ptr= & r_linea.stock_num;

         obind[3].ptr= & r_linea.manu_code;

         obind[4].ptr= & r_linea.cantidad;

         obind[5].ptr= & r_linea.total_price;
         A4GL_pop_params(obind,6);
         }
            ERR_CHK_ERROR  { A4GL_chk_err(63,_module_name); }
         A4GL_clr_ignore_error_list();
         /* CMD : E_CMD_INSERT_CMD Line 64 E_MET_FUNCTION_DEFINITION */
         A4GLSTK_setCurrentLine(_module_name,64);
         aclfgli_clr_err_flg();
         {
         static struct BINDING ibind[6]={

         {NULL,2,0,0,0,0,NULL},
         {NULL,2,0,0,0,0,NULL},
         {NULL,2,0,0,0,0,NULL},
         {NULL,0,20,0,0,0,NULL},
         {NULL,2,0,0,0,0,NULL},
         {NULL,5,4098,0,0,0,NULL}
         };

         ibind[0].ptr=&r_linea.item_num;

         ibind[1].ptr=&r_linea.order_num;

         ibind[2].ptr=&r_linea.stock_num;

         ibind[3].ptr=&r_linea.manu_code;

         ibind[4].ptr=&r_linea.cantidad;

         ibind[5].ptr=&r_linea.total_price;
         A4GL_execute_implicit_sql(A4GL_prepare_select(ibind,6,0,0,"INSERT INTO items VALUES (   ?,   ?,   ?,   ?,   ?,   ?)",_module_name,64,0,0),1,0,0);
         }
            ERR_CHK_SQLERROR  { A4GL_chk_err(64,_module_name); }
            ERR_CHK_ERROR  { A4GL_chk_err(64,_module_name); }
         A4GL_clr_ignore_error_list();
         /* CMD : E_CMD_IF_CMD Line 65 E_MET_FUNCTION_DEFINITION */
         A4GLSTK_setCurrentLine(_module_name,65);
         aclfgli_clr_err_flg();

         A4GL_push_long(a4gl_status);
         A4GL_push_long(0);
         A4GL_pushop(OP_NOT_EQUAL);
         if (A4GL_pop_bool()) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_SQL_TRANSACT_CMD Line 66 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,66);
            aclfgli_clr_err_flg();
            A4GLSQL_commit_rollback(0);
               ERR_CHK_SQLERROR  { A4GL_chk_err(66,_module_name); }
               ERR_CHK_ERROR  { A4GL_chk_err(66,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_ERROR_CMD Line 67 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,67);
            aclfgli_clr_err_flg();
            A4GL_push_char("❌ [FourGen] Fallo transaccion de detalles. Cambios revertidos.");
            A4GL_display_error(-1,0);
               ERR_CHK_ERROR  { A4GL_chk_err(67,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_RETURN_CMD Line 68 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,68);
            aclfgli_clr_err_flg();
            A4GLSTK_popFunction_nl(0,68);
            A4GL_copy_back_blobs(_blobdata,0);
            return 0;
         }
         CONTINUE_BLOCK_3:    ;
         i+=_step;
      }
   }
   END_BLOCK_3:    ;
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_SQL_TRANSACT_CMD Line 71 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,71);
   aclfgli_clr_err_flg();
   A4GLSQL_commit_rollback(1);
      ERR_CHK_SQLERROR  { A4GL_chk_err(71,_module_name); }
      ERR_CHK_ERROR  { A4GL_chk_err(71,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_ERROR_CMD Line 72 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,72);
   aclfgli_clr_err_flg();
   A4GL_push_char("🎉 [FourGen MBD] Transaccion e inserciones dinamicas guardadas con éxito.");
   A4GL_display_error(-1,0);
      ERR_CHK_ERROR  { A4GL_chk_err(72,_module_name); }
   A4GLSTK_popFunction_nl(0,74);
   A4GL_copy_back_blobs(_blobdata,0);
   return 0;
}

/* END OF MODULE */
