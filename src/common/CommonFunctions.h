
#ifndef COMMONFUNCTIONS_H
#define COMMONFUNCTIONS_H

#include <afx.h>
#include "Strings.h"
#include "DLL/GComp.h"

void Msg(int MinimalVerbosityLevel, const char *msg, ...);
void SystemErrorMessage();
void PrintTime();
void SendInfoMessage(TInfoMessageType MsgType, LPARAM lParam);

bool IsValidFileName(GCString& String);
bool FileExist(LPCSTR FName);
long GetFileSize(GCString& FileName);
bool DirectoryExist(LPCSTR DirName);

void DumbCreateDirectory(char *dir);
//Our CreateDirectory will create all parent dirs, if they not exist
void CreateDirectory(const GCString& DirName);

//The names of a dump come from the file being read. SetTargetDirectory()
//gives the directory of the dump (NULL - none); CheckTargetName() refuses
//("throw NULL") a name below it that leads out of it
void SetTargetDirectory(LPCSTR DirName);
void CheckTargetName(LPCSTR FileName);

//The name of an element of a storage in the code page of the system
GCString NarrowName(const wchar_t* Name);

CStringArray* SplitPath(const GCString& Path);

void CopyFile(FILE* dest, FILE* src);

//Файлы, пропускаемые при обходе каталога
bool IsIgnoredFile(LPCSTR FileName);
bool IsIgnoredFolder(LPCSTR FileName);
bool FilesExist(LPCSTR Mask);

int MangleFileName(GCString& str);
GCString Suffix(GCString& str);

#endif
