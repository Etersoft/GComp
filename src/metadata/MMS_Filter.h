
#ifndef MMS_Filter_H
#define MMS_Filter_H

#include "Declarations.h"


class CMMSFilter
{
private:
	CStringArray* Filter;
	int Level;
	bool Found; //an object or a file of the last level passed

public:
	void Init(char* Str);
	CMMSFilter();
	~CMMSFilter();

public:
	bool IsEmpty() {return Filter == NULL || Filter->GetSize() == 0;};
	int Down() {return ++Level;};
	int Up()   {return --Level;};
	bool Test(CMMSObject* Object, CNameTableRecord* Record);
	bool Test(const GCString& Name);
	//the filter names something that is not there
	bool NothingFound() {return !IsEmpty() && !Found;};
};

#endif