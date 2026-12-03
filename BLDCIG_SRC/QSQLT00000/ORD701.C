£define SQL_BLOB_INIT(s) ésizeof(s)-1, s è
£define SQL_CLOB_INIT(s) ésizeof(s)-1, s è
£define SQL_DBCLOB_INIT(s) é(sizeof(s)/2)-1,sè
£define SQL_VARBINARY_INIT(s) ésizeof(s)-1, sè
£define SQL_FILE_READ  2
£define SQL_FILE_CREATE 8
£define SQL_FILE_OVERWRITE 16
£define SQL_FILE_APPEND 32
£pragma linkage (QSQROUTE,OS)
£pragma map (QSQROUTE,"QSYS/QSQROUTE")
£pragma linkage (QSQLOPEN,OS)
£pragma map (QSQLOPEN,"QSYS/QSQLOPEN")
£pragma linkage (QSQLCLSE,OS)
£pragma map (QSQLCLSE,"QSYS/QSQLCLSE")
£pragma linkage (QSQLCMIT,OS)
£pragma map (QSQLCMIT,"QSYS/QSQLCMIT")
typedef _Packed struct QSQROUTE_COMM_AREA é
   unsigned char sql_eye_catcher°8§;
            short sql_stmt_num;
   unsigned char sql_sqlstate°5§;
            char sql_control;
            long sql_sqlcode;
            long sql_rows;
            long sql_rel_pos1;
            long sql_rel_pos2;
            char sql_reserved°40§;
   è QSQROUTE_COMM_AREA;
£pragma datamodel(P128)
void extern QSQROUTE(QSQROUTE_COMM_AREA *, ... );
void extern QSQLOPEN(QSQROUTE_COMM_AREA *, ... );
void extern QSQLCLSE(QSQROUTE_COMM_AREA *, ... );
void extern QSQLCMIT(QSQROUTE_COMM_AREA *, ... );
void extern SQL_Route3(QSQROUTE_COMM_AREA *, ... );
£pragma datamodel(pop)
£include "qsys/qasqh/stdlib"
£include "qsys/qasqh/stdio"
£include "qsys/qasqh/string"
£include "qsys/qasqh/decimal"
£include "qsys/qasqh/wcstr"
£include "qsys/qasqh/wchar"
£include "qsys/qasqh/stddef"
£include "qsys/qasqh/trgbuf"
£include "qsys/qasqh/pointer"
£include "qsys/qasqh/micommon"
£include "qsys/qasqh/cpyblap"
£include "qsys/qasqh/sqlproc"
£include "qsys/qasqh/cpybytes"
£define cpybytes _CPYBYTES
/***$$$
EXEC SQL SET OPTION SQLMODE = *SQLTRIG( N )
$$$***/
/***$$$
EXEC SQL BEGIN DECLARE SECTION
$$$***/
static struct SQLDLINK * SQLDLPTR;
typedef _Packed struct SQLDLINK é
    short SQL_DL_LEN;
    char SQL_DL_VERS°5§;
    char SQL_DL_TYPE°4§;
    char SQL_DL_URLLEN°5§;
    char pad8°8§;
    char SQL_DL_URLCMMT°32718§; è;
static long SQLP_INT_VAR;
static short SQLP_INT_VAR_IND;
static char sqlcontrol;
£define SQLnlvl_1 0x80
£define SQLnlvl_0 0x7F
static unsigned short SQL_JobCCSID;
static long SQL_RETURN_CODE;
static long long SQL_ARRAY_INDEX;
static long SQL_ARRAY_SOURCE;
typedef _Packed struct é
long totalL;
short itemIdent;
/***$$$
VARCHAR tokens°1025§;
$$$***/
 _Packed struct é short len;
         char data°1025§;è
tokens;
 è SQLMsgT;
static SQLMsgT SQLMsg;
extern void SQLSendMessageDiagOpt(const char*, const char*, long, const char*, short, const char*);
£pragma argopt(SQLSendMessageDiagOpt)
static short SQLmsgL;
static char SQLmsgTxt°1025§;
void SQLGetDiagValue(long, void*);
typedef struct é
  short SQLtrigEvent;
è SQLPROC_DATA_T;
£ifdef ORID
  £undef ORID
£endif
£ifdef ORYEAR
  £undef ORYEAR
£endif
£ifdef ORCUID
  £undef ORCUID
£endif
£ifdef ORDATE
  £undef ORDATE
£endif
£ifdef ORDATDEL
  £undef ORDATDEL
£endif
£ifdef ORDATCLO
  £undef ORDATCLO
£endif
typedef struct é
decimal(6,0) ORID;
short SQLP_I1;
decimal(4,0) ORYEAR;
short SQLP_I2;
decimal(5,0) ORCUID;
short SQLP_I3;
decimal(8,0) ORDATE;
short SQLP_I4;
decimal(8,0) ORDATDEL;
short SQLP_I5;
decimal(8,0) ORDATCLO;
short SQLP_I6;
è SQL_ROW_T;
/***$$$
EXEC SQL END DECLARE SECTION
$$$***/
/*----------------------------------*/
static int SQLPROCH(const char *);
/*----------------------------------*/
static void SQLSetIsolationLevel(char);
/*----------------------------------*/
static void SQLGetDiagErrorMessage(void);
/***$$$
EXEC SQL BEGIN DECLARE SECTION
$$$***/
void main(int argc, char * argv°§) é
Qdb_Trigger_Buffer_t * trigBuffer;
char * trigPtr;
char * oRecPtr;
char * nRecPtr;
char * oNBMPtr;
char * nNBMPtr;
SQLPROC_DATA_T sqlData;
SQLPROC_DATA_T * sqlDataPtr = &sqlData;
short SQLP_IND0 = 0;
long SQLCODE;
char SQLSTATE°5§;
long sqlcode_sav;
char sqlstate_sav°5§;
short sqlp_len;
long long SQL_ROW_COUNT;
long SQL_RETURN_STATUS;
SQL_ROW_T N;
SQL_ROW_T * N_x;
/***$$$
EXEC SQL END DECLARE SECTION
$$$***/
SQLCODE = 0;
memset(SQLSTATE, '0', 5);
SQL_JobCCSID = SQLRetrieveJobCCSIDOpt();
sqlcontrol = 0x00;
trigBuffer = (Qdb_Trigger_Buffer_t *)argv°1§;
trigPtr = (char *)trigBuffer;
oRecPtr = trigPtr+trigBuffer->Old_Record_Offset;
nRecPtr = trigPtr+trigBuffer->New_Record_Offset;
oNBMPtr = trigPtr+trigBuffer->Old_Record_Null_Byte_Map;
nNBMPtr = trigPtr+trigBuffer->New_Record_Null_Byte_Map;
sqlDataPtr->SQLtrigEvent = trigBuffer->Trigger_Event°0§ - '0';
if (trigBuffer->Commit_Lock_Level°0§ |= '1')
  SQLSetIsolationLevel(trigBuffer->Commit_Lock_Level°0§);
if (sqlDataPtr->SQLtrigEvent == 2)
N.SQLP_I1 = SQLP_NULLIND;
else éN.SQLP_I1 = (*(nNBMPtr+0) == 0xF1) ? SQLP_NULLIND : 0;è
if (N.SQLP_I1 >= 0)
N.ORID = * (decimal(6,0) *)nRecPtr;
else N.ORID = 0;
nRecPtr += sizeof(decimal(6,0));
if (sqlDataPtr->SQLtrigEvent == 2)
N.SQLP_I2 = SQLP_NULLIND;
else éN.SQLP_I2 = (*(nNBMPtr+1) == 0xF1) ? SQLP_NULLIND : 0;è
if (N.SQLP_I2 >= 0)
N.ORYEAR = * (decimal(4,0) *)nRecPtr;
else N.ORYEAR = 0;
nRecPtr += sizeof(decimal(4,0));
if (sqlDataPtr->SQLtrigEvent == 2)
N.SQLP_I3 = SQLP_NULLIND;
else éN.SQLP_I3 = (*(nNBMPtr+2) == 0xF1) ? SQLP_NULLIND : 0;è
if (N.SQLP_I3 >= 0)
N.ORCUID = * (decimal(5,0) *)nRecPtr;
else N.ORCUID = 0;
nRecPtr += sizeof(decimal(5,0));
if (sqlDataPtr->SQLtrigEvent == 2)
N.SQLP_I4 = SQLP_NULLIND;
else éN.SQLP_I4 = (*(nNBMPtr+3) == 0xF1) ? SQLP_NULLIND : 0;è
if (N.SQLP_I4 >= 0)
N.ORDATE = * (decimal(8,0) *)nRecPtr;
else N.ORDATE = 0;
nRecPtr += sizeof(decimal(8,0));
if (sqlDataPtr->SQLtrigEvent == 2)
N.SQLP_I5 = SQLP_NULLIND;
else éN.SQLP_I5 = (*(nNBMPtr+4) == 0xF1) ? SQLP_NULLIND : 0;è
if (N.SQLP_I5 >= 0)
N.ORDATDEL = * (decimal(8,0) *)nRecPtr;
else N.ORDATDEL = 0;
nRecPtr += sizeof(decimal(8,0));
if (sqlDataPtr->SQLtrigEvent == 2)
N.SQLP_I6 = SQLP_NULLIND;
else éN.SQLP_I6 = (*(nNBMPtr+5) == 0xF1) ? SQLP_NULLIND : 0;è
if (N.SQLP_I6 >= 0)
N.ORDATCLO = * (decimal(8,0) *)nRecPtr;
else N.ORDATCLO = 0;
nRecPtr += sizeof(decimal(8,0));
SQLP_L2:
/***$$$
EXEC SQL UPDATE BLDCIG_DTA . CUSTOMER SET CULASTORD =  :N.ORDATE :N.SQLP_I4 WHERE BLDCIG_DTA.CUSTOMER . CUID =  :N.ORCUID :N.SQLP_I3
$$$***/
é
£pragma datamodel(P128)
struct QSQROUTE_COMM_AREA
qsqroute_comm_area = é"QSQNOTCA", -8, "00000", 'ç0'è;
static _Packed struct é
         short SQL_HEADER_LENGTH;
         short SQL_STMT_NUM;
         long SQL_INVOKE;
         char SQL_DATA_RETURNED;
         char SQL_RESERVED°119§;
è SQL_STRUCT = é128,    7,0,'0'è;
  _Packed struct é
       decimal(8,0) SQL_VAR_1;
       decimal(5,0) SQL_VAR_3;
       short SQL_VAR_5°2§;
è SQL_STRUCT_HV;
qsqroute_comm_area.sql_control=sqlcontrol;
  SQL_STRUCT_HV.SQL_VAR_1 = N.ORDATE;
  SQL_STRUCT_HV.SQL_VAR_5°0§=N.SQLP_I4;
  SQL_STRUCT_HV.SQL_VAR_3 = N.ORCUID;
  SQL_STRUCT_HV.SQL_VAR_5°1§=N.SQLP_I3;
  SQL_Route3 ((QSQROUTE_COMM_AREA * )&qsqroute_comm_area,
             &SQL_STRUCT,&SQL_STRUCT_HV);
  SQLCODE=qsqroute_comm_area.sql_sqlcode;
  cpybytes(SQLSTATE,qsqroute_comm_area.sql_sqlstate,5);
£pragma datamodel(pop)
è
if (memcmp(SQLSTATE,"00000",5) |= 0)
é
if (SQLPROCH(SQLSTATE) == 1) é
  goto SQL_END_N;
è
è
SQL_END_SQLP_L2: ;
SQL_END_N:
  ;
if (sqlDataPtr->SQLtrigEvent |= 2) é
oRecPtr = trigPtr+trigBuffer->Old_Record_Offset;
nRecPtr = trigPtr+trigBuffer->New_Record_Offset;
è
if (SQLCODE < 0) é
  SQLGetDiagErrorMessage();
  SQLSendMessageDiagOpt("ORD701_INSERT_ORDER","BLDCIG_DTA",SQLCODE,SQLSTATE,SQLmsgL,SQLmsgTxt);
è
return; è
/*----------------------------------*/
static int SQLPROCH(char SQLSTATE°5§) é
  if ((SQLSTATE°0§ == '0') &&
      ((SQLSTATE°1§ >= '0') && (SQLSTATE°1§ <= '2')))
    return 0;
  return 1;
è
/*----------------------------------*/
/*----------------------------------*/
static void SQLSetIsolationLevel(char SQLLVL) é
  long SQLCODE;
  char SQLSTATE°5§;
  if (SQLLVL == '0')
/***$$$
    EXEC SQL SET TRANSACTION ISOLATION LEVEL NONE
$$$***/
é
£pragma datamodel(P128)
struct QSQROUTE_COMM_AREA
qsqroute_comm_area = é"QSQNOTCA",     8, "00000", 'ç0'è;
qsqroute_comm_area.sql_control=sqlcontrol;
  QSQROUTE ((QSQROUTE_COMM_AREA * )&qsqroute_comm_area);
  SQLCODE=qsqroute_comm_area.sql_sqlcode;
  cpybytes(SQLSTATE,qsqroute_comm_area.sql_sqlstate,5);
£pragma datamodel(pop)
è
  else if (SQLLVL == '1')
/***$$$
    EXEC SQL SET TRANSACTION ISOLATION LEVEL READ UNCOMMITTED, READ WRITE
$$$***/
é
£pragma datamodel(P128)
struct QSQROUTE_COMM_AREA
qsqroute_comm_area = é"QSQNOTCA",     9, "00000", 'ç0'è;
qsqroute_comm_area.sql_control=sqlcontrol;
  QSQROUTE ((QSQROUTE_COMM_AREA * )&qsqroute_comm_area);
  SQLCODE=qsqroute_comm_area.sql_sqlcode;
  cpybytes(SQLSTATE,qsqroute_comm_area.sql_sqlstate,5);
£pragma datamodel(pop)
è
  else if (SQLLVL == '2')
/***$$$
    EXEC SQL SET TRANSACTION ISOLATION LEVEL READ COMMITTED
$$$***/
é
£pragma datamodel(P128)
struct QSQROUTE_COMM_AREA
qsqroute_comm_area = é"QSQNOTCA",    10, "00000", 'ç0'è;
qsqroute_comm_area.sql_control=sqlcontrol;
  QSQROUTE ((QSQROUTE_COMM_AREA * )&qsqroute_comm_area);
  SQLCODE=qsqroute_comm_area.sql_sqlcode;
  cpybytes(SQLSTATE,qsqroute_comm_area.sql_sqlstate,5);
£pragma datamodel(pop)
è
  else if (SQLLVL == '3')
/***$$$
    EXEC SQL SET TRANSACTION ISOLATION LEVEL ALL
$$$***/
é
£pragma datamodel(P128)
struct QSQROUTE_COMM_AREA
qsqroute_comm_area = é"QSQNOTCA",    11, "00000", 'ç0'è;
qsqroute_comm_area.sql_control=sqlcontrol;
  QSQROUTE ((QSQROUTE_COMM_AREA * )&qsqroute_comm_area);
  SQLCODE=qsqroute_comm_area.sql_sqlcode;
  cpybytes(SQLSTATE,qsqroute_comm_area.sql_sqlstate,5);
£pragma datamodel(pop)
è
è
/*----------------------------------*/
/*----------------------------------*/
static void SQLGetDiagErrorMessage(void) é
  long SQLCODE;
  char SQLSTATE°5§;
/***$$$
  EXEC SQL GET DIAGNOSTICS EXCEPTION 1
           :SQLmsgL = MESSAGE_LENGTH,
           :SQLmsgTxt = MESSAGE_TEXT
$$$***/
é
£pragma datamodel(P128)
struct QSQROUTE_COMM_AREA
qsqroute_comm_area = é"QSQNOTCA", -9, "00000", 'ç0'è;
static _Packed struct é
         short SQL_HEADER_LENGTH;
         short SQL_STMT_NUM;
         long SQL_INVOKE;
         char SQL_RESERVED°120§;
è SQL_STRUCT = é128,   12,0è;
  _Packed struct é
         char SQL_DATA_RETURNED;
         char SQL_RESERVED°15§;
       short SQL_VAR_1;
       char SQL_VAR_2°1025§;
è SQL_STRUCT_HV;
qsqroute_comm_area.sql_control=sqlcontrol;
  SQL_Route3 ((QSQROUTE_COMM_AREA * )&qsqroute_comm_area,
            &SQL_STRUCT,&SQL_STRUCT_HV);
  if (SQL_STRUCT_HV.SQL_DATA_RETURNED == '1')
    é
       SQLmsgL = SQL_STRUCT_HV.SQL_VAR_1;
       cpybytes(SQLmsgTxt,SQL_STRUCT_HV.SQL_VAR_2,1025);
    è
  SQLCODE=qsqroute_comm_area.sql_sqlcode;
  cpybytes(SQLSTATE,qsqroute_comm_area.sql_sqlstate,5);
£pragma datamodel(pop)
è
è
/*----------------------------------*/
