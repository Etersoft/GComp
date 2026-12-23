
#ifndef GComp_H
#define GComp_H

#include <afx.h>

// The following ifdef block is the standard way of creating macros which make exporting 
// from a DLL simpler. All files within this DLL are compiled with the GCOMPDLL_EXPORTS
// symbol defined on the command line. this symbol should not be defined on any project
// that uses this DLL. This way any other project whose source files include this file see 
// GCOMPDLL_API functions as being imported from a DLL, wheras this DLL sees symbols
// defined with this macro as being exported.
#ifdef GCOMPDLL_EXPORTS
#define GCOMPDLL_API __declspec(dllexport)
#else
#define GCOMPDLL_API __declspec(dllimport)
#endif



#ifndef BOOL
typedef int BOOL;
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef TRUE
#define TRUE 1
#endif

enum TCompoundTypes {
	by_extension = 0, //Do not use this when call DLL functions
	external_report = 1,
	meta_data = 2
};
enum TGComp_Languages {
	lang_Rus = 0,
	lang_Eng = 1,
	lang_Translit = 2
};
//Encoding of the text files of the source tree (modules, descriptions,
//forms...). 1C itself keeps CP1251.
enum TGComp_Encoding {
	enc_CP1251 = 0,
	enc_UTF8 = 1
};
//Line ends of the text files of the source tree; 1C itself keeps CRLF
enum TGComp_Eol {
	eol_Windows = 0,
	eol_Unix = 1
};
//The format of the source tree written by this version (see FormatVersion)
#define GCOMP_FORMAT_VERSION 11
//The oldest format this version compiles
#define GCOMP_FORMAT_OLDEST 11

enum TLogType {
	LogType_stdout = 0,
	LogType_file = 1,
	LogType_ListBox = 2
};

//Тип информации передаётся в wParam
enum TInfoMessageType {
	InfoMsg_Start = 0,
	InfoMsg_Stop = 1,
	InfoMsg_Total = 2,   //в lParam передаётся общее количество объектов
	InfoMsg_Progress = 3 //в lParam передаётся количество обработанных объектов
};


struct CGCompParameters
{
	char* CompoundFileName;
	char* DirectoryName;

	TCompoundTypes CompoundType;
	TGComp_Languages Language;
	
	// -1 - supress all messagess (quiet mode)
	// 0 - errors only
	// 1 - real deeds, if any
	// 2 - all together, checks included.
	// (maybe enum?)
	int Verbose;
	TLogType LogType;
	HWND hwndLog;

	BOOL NoOrdering;
	BOOL NoProfiles;
	BOOL NoEmptyMxl;
	BOOL TruncateMMS;
	BOOL NotParseForms; //диалоговые формы будут выгружены AsIs
	BOOL NoDefaults; //don't use default values when extracting objects in beauty strings
	BOOL SaveVersion; //save gcomp's version into file gcomp.ver
	BOOL NoEmptyFolders;

	BOOL MetadataBySubfolders;

	//Если не NULL, то это фильтр объекта для выгрузки/загрузки. 
	//Например:
	//   Справочник\Сотрудники
	//   Справочник\Сотрудники\ФормаСписка
	//   Справочник\*\МодульФормы
	char* MetadataPath;

	BOOL MxlText; //write a Markdown view .mxl.md next to every table (was the unused SaveWholeMMS)
	BOOL SortUserRightsObjects;
	BOOL SortFormControls;

	//progress reporter parameters
	HWND hwndInfoReceiver;
	UINT InfoMessage;

	//если внешний процесс установит эту переменную в TRUE, то в момент
	//отправки информационного сообщения работа gcomp.dll будет прервана
	BOOL volatile CancelWork;

	BOOL NoBrokenLinks; // не выгружать объекты прав и интерфейсов, ссылающиеся на отсутствующие метаданные

	BOOL MakeUserRightsInOneFile; // Создавать единый csv файл со всеми правами сразу (при компиляции игнорируется)

	//Takes the place of Reserved2 of GComp 2.2.15, so the fields before it
	//stay where they were
	TGComp_Encoding Encoding;

	//Format of the source tree, from gcomp.ini (Reserved3 of GComp 2.2.15):
	//2 - GComp 2.2.15 (a gcomp.ini without "format"); 3 - forms with
	//defaults by element class and position; 4 - without the usual
	//ПорядокОбъектов.ord and Container.Profile of a work book, one-line
	//descriptions in .mdp; 5 - descriptions in YAML (.yaml). Decompiling
	//always writes GCOMP_FORMAT_VERSION, compiling takes GCOMP_FORMAT_OLDEST
	//and newer.
	int FormatVersion;

	//Takes the place of Reserved4 of GComp 2.2.15
	TGComp_Eol Eol;

	//write every report and data processor of a configuration also as an
	//external report <object dir>\<name>.ert
	BOOL ExportERT;
};

extern "C" {
	GCOMPDLL_API const char* GComp_GetVersion();

	//The messages go to Handler (CP1251, without the end of the line) in
	//place of LogType; NULL - to LogType again
	typedef void (*TGComp_MessageHandler)(LPCSTR Message);
	GCOMPDLL_API void GComp_SetMessageHandler(TGComp_MessageHandler Handler);

	//Заполняет структуру CGCompParameters значениями по умолчанию
	GCOMPDLL_API void GComp_SetDefaults(CGCompParameters* Parameters);
	//Пытается считать настройки из файла. Эту функцию следует вызывать 
	//после разбора командной строки, чтобы настройки из файла заменили 
	//параметры командной строки, влияющие на формат внешних файлов.
	//Файл параметров (gcomp.ini) ищется в каталоге Parameters->DirectoryName
	GCOMPDLL_API void GComp_ReadSettings(CGCompParameters* Parameters);
	//Сохраняет настройки, влияющие на формат, в gcomp.ini
	GCOMPDLL_API void GComp_SaveSettings(CGCompParameters* Parameters);

	GCOMPDLL_API BOOL GComp_Decompile(CGCompParameters* Parameters);
	GCOMPDLL_API BOOL GComp_Compile(CGCompParameters* Parameters);

	//функции для выборочной декомпиляции диалоговых форм
	GCOMPDLL_API BOOL GComp_ParseMainMetadataStream(LPCSTR fname, HWND hLogWnd);
	GCOMPDLL_API BOOL GComp_DecompileDialogForm(LPCSTR dest_fname, LPCSTR src_fname, int nObjectID);
	GCOMPDLL_API BOOL GComp_ReadObjectNameCache(LPCSTR fname, HWND hLogWnd);
	GCOMPDLL_API BOOL GComp_CompileDialogForm(LPCSTR dest_fname, LPCSTR src_fname);
	GCOMPDLL_API BOOL GComp_AssembleMainMetadataStream(LPCSTR szDir, LPCSTR szDestFileName);

	//Транслирует имя объекта в путь
	GCOMPDLL_API BOOL GComp_MakeNamePath(LPCTSTR srcDir, 
		BOOL translite, 
		LPTSTR objName,
		int buffsize);
}

#endif