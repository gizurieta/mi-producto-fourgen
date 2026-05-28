#include "a4gl_incl_4glhdr.h"
extern int a4gl_lib_status;
static char *_module_name="midlevel.4gl";
A4GL_FUNCTION int aclfgl_consultar_customer (int n);
A4GL_FUNCTION int aclfgl_ejecutar_zoom_state (int n);
void init_global_variables_globals_5ddb(void);
A4GL_FUNCTION int aclfgl_refrescar_vista_vinculada (int n);
#define fgldate long
static char const _rcsid[]="$FGLIdent: midlevel.4gl Compiler-1.61  Log:Not Set $";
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




A4GL_FUNCTION int aclfgl_consultar_customer (int _nargs){
void *_blobdata=0;
static char *_functionName = "consultar_customer";
long l_id ;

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
   l_id=0;
   {int _lstatus=a4gl_status;
   A4GL_pop_params_and_save_blobs(_fbind,0,&_blobdata);
   if (_lstatus!=a4gl_status) { A4GL_chk_err(4,_module_name);  }
   }

   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_OPEN_FORM_CMD Line 6 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,6);
   aclfgli_clr_err_flg();

   A4GL_push_char("customer");A4GL_open_form("f_customer");
      ERR_CHK_ERROR  { A4GL_chk_err(6,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_DISPLAY_FORM_CMD Line 7 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,7);
   aclfgli_clr_err_flg();

   A4GL_disp_form("f_customer",-1);
      ERR_CHK_ERROR  { A4GL_chk_err(7,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_PROMPT_CMD Line 8 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,8);
   aclfgli_clr_err_flg();
   {
      int _attr_prompt=-1;
      int _attr_field=-1;
      char _style[256]="";
      char _sio_2[72];int _fld_dr= -9999;int _exec_block= 0;char *_sio_kw_2="s_prompt";int _acl_prompt_timeout=0;
      static struct aclfgl_event_list _sio_evt[]={
       {0}};
      memset(_sio_2,0,sizeof(_sio_2));
      A4GL_push_char("Ingrese la PK del Maestro a consultar: ");
      int _dtype_hint=0;
      _dtype_hint=2;
      if (A4GL_start_prompt(&_sio_2,_attr_prompt,0,0,_attr_field,"",_style,_dtype_hint)) {
         while (1) {
            CONTINUE_BLOCK_1: ;
            if (GET_AS_INT("s_prompt",_sio_2,"mode")==2) break;
            _exec_block=A4GL_prompt_loop_v2(&_sio_2,_acl_prompt_timeout,_sio_evt);
         }

         A4GL_pop_var2(&l_id,2,0);
      }
   }
   END_BLOCK_1: ;
      ERR_CHK_ERROR  { A4GL_chk_err(8,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_SELECT_CMD Line 10 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,10);
   aclfgli_clr_err_flg();
   {
   static struct BINDING ibind[1]={

   {NULL,2,0,0,0,0,NULL}
   };
   static struct BINDING obind[10]={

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

   ibind[0].ptr=&l_id;

   obind[0].ptr= & r_customer.customer_num;

   obind[1].ptr= & r_customer.fname;

   obind[2].ptr= & r_customer.lname;

   obind[3].ptr= & r_customer.company;

   obind[4].ptr= & r_customer.address1;

   obind[5].ptr= & r_customer.address2;

   obind[6].ptr= & r_customer.city;

   obind[7].ptr= & r_customer.state;

   obind[8].ptr= & r_customer.zipcode;

   obind[9].ptr= & r_customer.phone;
   A4GL_execute_implicit_select(A4GL_prepare_select(ibind,1,obind,10,"SELECT *  FROM customer WHERE customer_num=? ",_module_name,10,0,0),1); /* 0 */
   }
      ERR_CHK_SQLERROR  { A4GL_chk_err(10,_module_name); }
      ERR_CHK_ERROR  { A4GL_chk_err(10,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_IF_CMD Line 11 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,11);
   aclfgli_clr_err_flg();

   A4GL_push_long(a4gl_status);
   A4GL_push_long(0);
   A4GL_pushop(OP_EQUAL);
   if (A4GL_pop_bool()) {
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_CALL_CMD Line 12 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,12);
      aclfgli_clr_err_flg();

      A4GL_push_long(l_id);
      /* done print expr */
      {int _retvars;A4GL_set_status(0,0);
      A4GLSTK_setCurrentLine(_module_name,12);
      _retvars=aclfgl_refrescar_vista_vinculada(1);
      /* pr 1 */
      CHECK_NO_RETURN;
      }
         ERR_CHK_ERROR  { A4GL_chk_err(12,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_DISPLAY_CMD Line 13 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,13);
      aclfgli_clr_err_flg();

      A4GL_push_long(r_customer.customer_num);
      A4GL_disp_fields(1,0xffffffff,"formonly.customer_num",0,NULL);
         ERR_CHK_ERROR  { A4GL_chk_err(13,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_DISPLAY_CMD Line 14 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,14);
      aclfgli_clr_err_flg();

      A4GL_push_variable(&r_customer.fname,0x32000d);
      A4GL_disp_fields(1,0xffffffff,"formonly.fname",0,NULL);
         ERR_CHK_ERROR  { A4GL_chk_err(14,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_DISPLAY_CMD Line 15 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,15);
      aclfgli_clr_err_flg();

      A4GL_push_variable(&r_customer.lname,0x32000d);
      A4GL_disp_fields(1,0xffffffff,"formonly.lname",0,NULL);
         ERR_CHK_ERROR  { A4GL_chk_err(15,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_DISPLAY_CMD Line 16 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,16);
      aclfgli_clr_err_flg();

      A4GL_push_variable(&r_customer.company,0x32000d);
      A4GL_disp_fields(1,0xffffffff,"formonly.company",0,NULL);
         ERR_CHK_ERROR  { A4GL_chk_err(16,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_DISPLAY_CMD Line 17 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,17);
      aclfgli_clr_err_flg();

      A4GL_push_variable(&r_customer.address1,0x32000d);
      A4GL_disp_fields(1,0xffffffff,"formonly.address1",0,NULL);
         ERR_CHK_ERROR  { A4GL_chk_err(17,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_DISPLAY_CMD Line 18 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,18);
      aclfgli_clr_err_flg();

      A4GL_push_variable(&r_customer.address2,0x32000d);
      A4GL_disp_fields(1,0xffffffff,"formonly.address2",0,NULL);
         ERR_CHK_ERROR  { A4GL_chk_err(18,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_DISPLAY_CMD Line 19 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,19);
      aclfgli_clr_err_flg();

      A4GL_push_variable(&r_customer.city,0x32000d);
      A4GL_disp_fields(1,0xffffffff,"formonly.city",0,NULL);
         ERR_CHK_ERROR  { A4GL_chk_err(19,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_DISPLAY_CMD Line 20 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,20);
      aclfgli_clr_err_flg();

      A4GL_push_variable(&r_customer.state,0x140000);
      A4GL_disp_fields(1,0xffffffff,"formonly.state",0,NULL);
         ERR_CHK_ERROR  { A4GL_chk_err(20,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_DISPLAY_CMD Line 21 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,21);
      aclfgli_clr_err_flg();

      A4GL_push_variable(&r_customer.zipcode,0x140000);
      A4GL_disp_fields(1,0xffffffff,"formonly.zipcode",0,NULL);
         ERR_CHK_ERROR  { A4GL_chk_err(21,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_DISPLAY_CMD Line 22 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,22);
      aclfgli_clr_err_flg();

      A4GL_push_variable(&r_customer.phone,0x32000d);
      A4GL_disp_fields(1,0xffffffff,"formonly.phone",0,NULL);
         ERR_CHK_ERROR  { A4GL_chk_err(22,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_DISPLAY_ARRAY_CMD Line 23 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,23);
      aclfgli_clr_err_flg();
      {
         int _attr=-1;
         char _currAttr[256];
         int _fld_dr; int _exec_block= 0;
         char *_curr_win=0;char _sio_2[98];char *_sio_kw_2="s_disp_arr";
         static struct aclfgl_event_list _sio_evt[]={
         {-94,1,0,""},
          {0}};
         memset(_sio_2,0,sizeof(_sio_2));
         static struct BINDING obind[6]={
         {NULL,2,0,0,0,0,NULL},
         {NULL,2,0,0,0,0,NULL},
         {NULL,2,0,0,0,0,NULL},
         {NULL,0,20,0,0,0,NULL},
         {NULL,2,0,0,0,0,NULL},
         {NULL,5,4098,0,0,0,NULL},
         };

         obind[0].ptr= &arr_detalles[(A4GL_bounds_check(1-1,-1))].item_num;

         obind[1].ptr= &arr_detalles[(A4GL_bounds_check(1-1,-1))].order_num;

         obind[2].ptr= &arr_detalles[(A4GL_bounds_check(1-1,-1))].stock_num;

         obind[3].ptr= &arr_detalles[(A4GL_bounds_check(1-1,-1))].manu_code;

         obind[4].ptr= &arr_detalles[(A4GL_bounds_check(1-1,-1))].cantidad;

         obind[5].ptr= &arr_detalles[(A4GL_bounds_check(1-1,-1))].total_price;
         _curr_win=A4GL_get_currwin_name();
         SET("s_disp_arr",_sio_2,"no_arr",A4GL_get_count());
         SET("s_disp_arr",_sio_2,"binding",obind);
         SET("s_disp_arr",_sio_2,"nbind",6);
         SET("s_disp_arr",_sio_2,"srec",0);
         SET("s_disp_arr",_sio_2,"start_slice",-1);
         SET("s_disp_arr",_sio_2,"end_slice",-1);
         SET("s_disp_arr",_sio_2,"curr_display",(char*)A4GL_get_option_value('R'));

         SET("s_disp_arr",_sio_2,"arr_elemsize",sizeof(arr_detalles[0]));
         _fld_dr= -1;_exec_block=0;
         while (1) {
            CONTINUE_BLOCK_2: ;
            if (_exec_block==1) { break; }
            A4GL_ensure_current_window_is(_curr_win);
            {char *_p; _p=A4GL_get_currwin_name(); A4GL_ensure_current_window_is(_curr_win); A4GL_reset_state_for(&_sio_2,_sio_kw_2);  A4GL_ensure_current_window_is(_p);}

            _exec_block=A4GL_disp_arr_v2(&_sio_2,arr_detalles,"s_detalles",_attr,NULL,0,_sio_evt);
            if (_exec_block==-999)  {break;}
         }
      END_BLOCK_2:;
      A4GL_finish_screenio(&_sio_2,_sio_kw_2);
      }
         ERR_CHK_ERROR  { A4GL_chk_err(23,_module_name); }
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_ERROR_CMD Line 24 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,24);
      aclfgli_clr_err_flg();
      A4GL_push_char("[FourGen] Maestro localizado y Vista Vinculada sincronizada. Presione una tecla.");
      A4GL_display_error(-1,0);
         ERR_CHK_ERROR  { A4GL_chk_err(24,_module_name); }
   }
    else {
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_ERROR_CMD Line 26 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,26);
      aclfgli_clr_err_flg();
      A4GL_push_char("❌ ERROR: Registro maestro no encontrado.");
      A4GL_display_error(-1,0);
         ERR_CHK_ERROR  { A4GL_chk_err(26,_module_name); }
   }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_CLOSE_CMD Line 28 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,28);
   aclfgli_clr_err_flg();

   A4GL_close_form("f_customer");
      ERR_CHK_ERROR  { A4GL_chk_err(28,_module_name); }
   A4GLSTK_popFunction_nl(0,30);
   A4GL_copy_back_blobs(_blobdata,0);
   return 0;
}




A4GL_FUNCTION int aclfgl_ejecutar_zoom_state (int _nargs){
void *_blobdata=0;
static char *_functionName = "ejecutar_zoom_state";
char l_desc [15+1];
char l_id [2+1];
long l_sel ;

struct BINDING _fbind[1]={ /* 0 print_param_g */
{NULL,0,0,0,0,0,NULL}
};
char *_paramnames[1]={ /* 0 */ /*print_param_g */
0
};
 void *_objData[]={
NULL};
A4GLSTK_pushFunction_v2(_functionName,_paramnames,_nargs,_module_name,31,_objData);
if (_nargs!=0) {A4GL_set_status(-3002,0);A4GL_pop_args(_nargs);A4GLSTK_popFunction_nl(0,31);return -1;}

   init_module_variables();
   /* Print nullify */
   A4GL_setnull(0,&l_desc,0xf); /*1 */
   A4GL_setnull(0,&l_id,0x2); /*1 */
   l_sel=0;
   {int _lstatus=a4gl_status;
   A4GL_pop_params_and_save_blobs(_fbind,0,&_blobdata);
   if (_lstatus!=a4gl_status) { A4GL_chk_err(31,_module_name);  }
   }

   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_LET_CMD Line 35 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,35);
   aclfgli_clr_err_flg();

   l_sel=0;
      ERR_CHK_ERROR  { A4GL_chk_err(35,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_OPEN_WINDOW_CMD Line 36 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,36);
   aclfgli_clr_err_flg();
   {
   int _attr=0;
   char *_style=NULL;

   A4GL_push_long(6);A4GL_push_long(12);A4GL_push_long(10);A4GL_push_long(50);A4GL_cr_window("w_zoom",1,255,255,255,255,1,255,255,_attr,NULL /* STYLE */,0 /* TEXT */);
   }
      ERR_CHK_ERROR  { A4GL_chk_err(36,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_OPEN_FORM_CMD Line 37 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,37);
   aclfgli_clr_err_flg();

   A4GL_push_char("look_state");A4GL_open_form("f_zoom");
      ERR_CHK_ERROR  { A4GL_chk_err(37,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_DISPLAY_FORM_CMD Line 38 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,38);
   aclfgli_clr_err_flg();

   A4GL_disp_form("f_zoom",-1);
      ERR_CHK_ERROR  { A4GL_chk_err(38,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_DECLARE_CMD Line 39 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,39);
   aclfgli_clr_err_flg();
   {
   char *_sql;
   _sql="SELECT code,   sname  FROM state";
   A4GL_declare_cursor(0,A4GL_prepare_select(NULL,0,NULL,0,_sql,_module_name,39,0,0),0,A4GL_get_ident("midlevel","cur_zoom_state","a000cur_zoom_01641"));
   }
      ERR_CHK_SQLERROR  { A4GL_chk_err(39,_module_name); }
      ERR_CHK_ERROR  { A4GL_chk_err(39,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_OPEN_CURSOR_CMD Line 40 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,40);
   aclfgli_clr_err_flg();
   A4GL_open_cursor(A4GL_get_ident("midlevel","cur_zoom_state","a000cur_zoom_01641"),0,0);
      ERR_CHK_SQLERROR  { A4GL_chk_err(40,_module_name); }
      ERR_CHK_ERROR  { A4GL_chk_err(40,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_MENU_CMD Line 57 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,57);
   aclfgli_clr_err_flg();
   {
   void *m_3=0;
   int cmd_no_3= -1; /* n=3 */
      MENU_START_3: ;
      while (cmd_no_3!= -3) {
          if (cmd_no_3==0) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_FETCH_CMD Line 43 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,43);
            aclfgli_clr_err_flg();
            {
            static struct BINDING obind[2]={

            {NULL,0,2,0,0,0,NULL},
            {NULL,0,15,0,0,0,NULL}
            };

            obind[0].ptr= & l_id;

            obind[1].ptr= & l_desc;
            A4GL_fetch_cursor(A4GL_get_ident("midlevel","cur_zoom_state","a000cur_zoom_01641"),2,1,2,obind);
            }
               ERR_CHK_SQLERROR  { A4GL_chk_err(43,_module_name); }
               ERR_CHK_ERROR  { A4GL_chk_err(43,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_IF_CMD Line 44 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,44);
            aclfgli_clr_err_flg();

            A4GL_push_long(a4gl_status);
            A4GL_push_long(100);
            A4GL_pushop(OP_EQUAL);
            if (A4GL_pop_bool()) {
               A4GL_clr_ignore_error_list();
               /* CMD : E_CMD_CLOSE_SQL_CMD Line 45 E_MET_FUNCTION_DEFINITION */
               A4GLSTK_setCurrentLine(_module_name,45);
               aclfgli_clr_err_flg();
               A4GL_close_cursor(A4GL_get_ident("midlevel","cur_zoom_state","a000cur_zoom_01641"),1);
                  ERR_CHK_SQLERROR  { A4GL_chk_err(45,_module_name); }
                  ERR_CHK_ERROR  { A4GL_chk_err(45,_module_name); }
               A4GL_clr_ignore_error_list();
               /* CMD : E_CMD_OPEN_CURSOR_CMD Line 46 E_MET_FUNCTION_DEFINITION */
               A4GLSTK_setCurrentLine(_module_name,46);
               aclfgli_clr_err_flg();
               A4GL_open_cursor(A4GL_get_ident("midlevel","cur_zoom_state","a000cur_zoom_01641"),0,0);
                  ERR_CHK_SQLERROR  { A4GL_chk_err(46,_module_name); }
                  ERR_CHK_ERROR  { A4GL_chk_err(46,_module_name); }
               A4GL_clr_ignore_error_list();
               /* CMD : E_CMD_FETCH_CMD Line 47 E_MET_FUNCTION_DEFINITION */
               A4GLSTK_setCurrentLine(_module_name,47);
               aclfgli_clr_err_flg();
               {
               static struct BINDING obind[2]={

               {NULL,0,2,0,0,0,NULL},
               {NULL,0,15,0,0,0,NULL}
               };

               obind[0].ptr= & l_id;

               obind[1].ptr= & l_desc;
               A4GL_fetch_cursor(A4GL_get_ident("midlevel","cur_zoom_state","a000cur_zoom_01641"),2,1,2,obind);
               }
                  ERR_CHK_SQLERROR  { A4GL_chk_err(47,_module_name); }
                  ERR_CHK_ERROR  { A4GL_chk_err(47,_module_name); }
            }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_DISPLAY_CMD Line 49 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,49);
            aclfgli_clr_err_flg();

            A4GL_push_variable(&l_id,0x20000);
            A4GL_disp_fields(1,0xffffffff,"formonly.code",0,NULL);
               ERR_CHK_ERROR  { A4GL_chk_err(49,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_DISPLAY_CMD Line 50 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,50);
            aclfgli_clr_err_flg();

            A4GL_push_variable(&l_desc,0xf0000);
            A4GL_disp_fields(1,0xffffffff,"formonly.sname",0,NULL);
               ERR_CHK_ERROR  { A4GL_chk_err(50,_module_name); }
            /* FORCE AROUND MENU LOOP AGAIN */ cmd_no_3= -4;goto MENU_START_3;  /* 3 */
         }
          if (cmd_no_3==1) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_LET_CMD Line 52 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,52);
            aclfgli_clr_err_flg();
            A4GL_push_long(1);

            A4GL_pop_var2(&l_sel,2,0);
               ERR_CHK_ERROR  { A4GL_chk_err(52,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_EXT_CMD Line 53 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,53);
            cmd_no_3= -3;goto MENU_START_3;
            /* FORCE AROUND MENU LOOP AGAIN */ cmd_no_3= -4;goto MENU_START_3;  /* 3 */
         }
          if (cmd_no_3==2) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_LET_CMD Line 55 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,55);
            aclfgli_clr_err_flg();
            A4GL_push_char("  ");

            A4GL_pop_var2(&l_id,0,2);
               ERR_CHK_ERROR  { A4GL_chk_err(55,_module_name); }
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_EXT_CMD Line 56 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,56);
            cmd_no_3= -3;goto MENU_START_3;
            /* FORCE AROUND MENU LOOP AGAIN */ cmd_no_3= -4;goto MENU_START_3;  /* 3 */
         }
          if (cmd_no_3==3) {
            A4GL_clr_ignore_error_list();
            /* CMD : E_CMD_EXT_CMD Line 57 E_MET_FUNCTION_DEFINITION */
            A4GLSTK_setCurrentLine(_module_name,57);
            cmd_no_3= -3;goto MENU_START_3;
            /* FORCE AROUND MENU LOOP AGAIN */ cmd_no_3= -4;goto MENU_START_3;  /* 3 */
         }
         if (cmd_no_3== -1) {
            char *_mntitle;
            char *_mnoptiontitle;
            /* PRINT EXPR */
            A4GL_push_char(" ZOOM SELECCION DE ESTADO ");
            /* END PRINT EXPR */
            _mntitle=A4GL_char_pop(); /* ... */
            m_3=(void *)A4GL_new_menu_create_with_attr(_mntitle,1,1,2,0,"","","","","");
            free(_mntitle);

            A4GL_add_menu_option(m_3, "Siguiente","EMPTY","Ver prox. registro",0,0);

            A4GL_add_menu_option(m_3, "Seleccionar","EMPTY","Confirmar dato",0,0);

            A4GL_add_menu_option(m_3, "Cancelar","EMPTY","Salir",0,0);
            A4GL_add_menu_action(m_3, "fgl_exit_menu",3);
            A4GL_finish_create_menu(m_3);
            cmd_no_3= -2;
            continue;
         }
         CONTINUE_BLOCK_3:    ;

         A4GL_ensure_menu_option(0, m_3, "Siguiente","EMPTY","Ver prox. registro",0,0);

         A4GL_ensure_menu_option(1, m_3, "Seleccionar","EMPTY","Confirmar dato",0,0);

         A4GL_ensure_menu_option(2, m_3, "Cancelar","EMPTY","Salir",0,0);
         cmd_no_3=A4GL_menu_loop_v2(m_3,0);
      }
      A4GL_free_menu(m_3);
   }
   END_BLOCK_3:    ;
      ERR_CHK_ERROR  { A4GL_chk_err(57,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_CLOSE_SQL_CMD Line 58 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,58);
   aclfgli_clr_err_flg();
   A4GL_close_cursor(A4GL_get_ident("midlevel","cur_zoom_state","a000cur_zoom_01641"),1);
      ERR_CHK_SQLERROR  { A4GL_chk_err(58,_module_name); }
      ERR_CHK_ERROR  { A4GL_chk_err(58,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_CLOSE_CMD Line 59 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,59);
   aclfgli_clr_err_flg();

   A4GL_close_form("f_zoom");
      ERR_CHK_ERROR  { A4GL_chk_err(59,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_CLOSE_CMD Line 60 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,60);
   aclfgli_clr_err_flg();

   A4GL_remove_window("w_zoom");
      ERR_CHK_ERROR  { A4GL_chk_err(60,_module_name); }
   A4GL_clr_ignore_error_list();
   /* CMD : E_CMD_IF_CMD Line 61 E_MET_FUNCTION_DEFINITION */
   A4GLSTK_setCurrentLine(_module_name,61);
   aclfgli_clr_err_flg();

   A4GL_push_long(l_sel);
   A4GL_push_long(1);
   A4GL_pushop(OP_EQUAL);
   if (A4GL_pop_bool()) {
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_RETURN_CMD Line 61 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,61);
      aclfgli_clr_err_flg();

      A4GL_push_variable(&l_id,0x20000);
      A4GLSTK_popFunction_nl(1,61);
      A4GL_copy_back_blobs(_blobdata,1);
      return 1;
   }
    else {
      A4GL_clr_ignore_error_list();
      /* CMD : E_CMD_RETURN_CMD Line 61 E_MET_FUNCTION_DEFINITION */
      A4GLSTK_setCurrentLine(_module_name,61);
      aclfgli_clr_err_flg();
      A4GL_push_char("  ");
      A4GLSTK_popFunction_nl(1,61);
      A4GL_copy_back_blobs(_blobdata,1);
      return 1;
   }
   A4GLSTK_popFunction_nl(0,63);
   A4GL_copy_back_blobs(_blobdata,0);
   return 0;
}

/* END OF MODULE */
