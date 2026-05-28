#include "a4gl_incl_4glhdr.h"
extern int a4gl_lib_status;
static char *_module_name="globals.4gl";
#define fgldate long
static char const _rcsid[]="$FGLIdent: globals.4gl Compiler-1.61  Log:Not Set $";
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
struct S_dynelem_arr_detalles {
   long item_num ;
   long order_num ;
   long stock_num ;
   char manu_code [20+1];
   long cantidad ;
   fgldecimal total_price ;
};
typedef struct S_dynelem_arr_detalles _dynelem_arr_detalles;
_dynelem_arr_detalles *arr_detalles=0;
long g_int_flag ;
long g_status ;
struct {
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

static int _done_init_global_variables=1;
A4GL_INTERNAL_FUNCTION void init_global_variables_globals_5ddb(void) {
 static void *_objData[]={
NULL};
   if (_done_init_global_variables==0) return;
   _done_init_global_variables=0;
   A4GL_register_global_objects(_module_name, _objData);
   A4GL_check_version(_module_name,"1.6",1);
   A4GL_check_dependant_tables(_module_name, _CompileTimeSQLType, _dependantTables);
   /* Print nullify */
   g_int_flag=0;
   g_status=0;
   r_customer.customer_num=0;
   A4GL_setnull(13,&r_customer.fname,0x32); /*1 */
   A4GL_setnull(13,&r_customer.lname,0x32); /*1 */
   A4GL_setnull(13,&r_customer.company,0x32); /*1 */
   A4GL_setnull(13,&r_customer.address1,0x32); /*1 */
   A4GL_setnull(13,&r_customer.address2,0x32); /*1 */
   A4GL_setnull(13,&r_customer.city,0x32); /*1 */
   A4GL_setnull(0,&r_customer.state,0x14); /*1 */
   A4GL_setnull(0,&r_customer.zipcode,0x14); /*1 */
   A4GL_setnull(13,&r_customer.phone,0x32); /*1 */
}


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
   init_global_variables_globals_5ddb();
   // Initialise any other global variables
}

/* END OF MODULE */
