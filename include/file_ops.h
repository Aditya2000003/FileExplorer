#ifndef FILE_OPS_H
#define FILE_OPS_H

#include <string>
using namespace std;

void listFiles(const string &path);
void changeDirectory(string &currentPath, const string &folder);
void copyFile(const string &src, const string &dest);
void moveFile(const string &src, const string &dest);
void deleteFile(const string &file);
void searchFile(const string &path, const string &name);
void showPermissions(const string &file);

#endif
