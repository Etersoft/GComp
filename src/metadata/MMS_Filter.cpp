
#include "CommonFunctions.h"
#include "MMS_Filter.h"
#include "MMS.h"
#include "NameTable.h"


void CMMSFilter::Init(char* str)
{
	if( Filter != NULL ) delete Filter;

	if( str == NULL || strlen(str) == 0 )
		Filter = NULL;
	else
	{
		GCString Str;
		Str.Format("\\%s", str);
		Str.Replace('.', '\\');
		Str.Replace('/', '\\');
		Filter = SplitPath(Str);
	}
	Level = 0;
	Found = false;
}

CMMSFilter::CMMSFilter()
{
	Filter = NULL;
	Level = 0;
	Found = false;
}

CMMSFilter::~CMMSFilter()
{
	if( Filter != NULL ) delete Filter;
}

bool CMMSFilter::Test(CMMSObject* Object, CNameTableRecord* Record)
{
	if( Filter == NULL ) return true;
	if( Filter->GetSize() <= Level ) return true;

	CString FilterString = Filter->GetAt(Level);

	bool Last = Filter->GetSize() == Level + 1;
	bool Passed = FilterString.IsEmpty() || FilterString == '*' ||
		(Object != NULL && FilterString.CollateNoCase(Object->sID) == 0) ||
		(Record != NULL && (
			FilterString.CollateNoCase(Record->Type1C) == 0 ||
			FilterString.CollateNoCase(Record->sID) == 0 ||
			FilterString.CollateNoCase(Record->Dir) == 0 ||
			FilterString.CollateNoCase(Record->FileName) == 0));
	if( Passed && Last ) Found = true;

	return Passed;
}

bool CMMSFilter::Test(const GCString& Name)
{
	if( Filter == NULL ) return true;
	if( Filter->GetSize() <= Level ) return true;

	if( Name == Filter->GetAt(Level) )
	{
		if( Filter->GetSize() == Level + 1 ) Found = true;
		return true;
	}
	else
		return false;
}