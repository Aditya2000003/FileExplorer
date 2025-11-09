#include "file_ops.h"
#include <iostream>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fstream>

using namespace std;

void listFiles(const string &path) {
    DIR *dir = opendir(path.c_str());
    if (!dir) {
        perror("Unable to open directory");
        return;
    }

    struct dirent *entry;
    cout << "\nFiles in " << path << ":\n";
    while ((entry = readdir(dir)) != nullptr) {
        cout << " - " << entry->d_name << endl;
    }
    closedir(dir);
}

void changeDirectory(string &currentPath, const string &folder) {
    string newPath = currentPath + "/" + folder;
    if (chdir(newPath.c_str()) == 0) {
        currentPath = newPath;
    } else {
        perror("Cannot change directory");
    }
}

void copyFile(const string &src, const string &dest) {
    ifstream in(src, ios::binary);
    ofstream out(dest, ios::binary);
    if (!in || !out) {
        cerr << "Error opening files." << endl;
        return;
    }
    out << in.rdbuf();
    cout << "File copied successfully.\n";
}

void moveFile(const string &src, const string &dest) {
    if (rename(src.c_str(), dest.c_str()) == 0)
        cout << "File moved successfully.\n";
    else
        perror("Error moving file");
}

void deleteFile(const string &file) {
    if (remove(file.c_str()) == 0)
        cout << "File deleted successfully.\n";
    else
        perror("Error deleting file");
}

void searchFile(const string &path, const string &name) {
    DIR *dir = opendir(path.c_str());
    if (!dir) return;

    struct dirent *entry;
    while ((entry = readdir(dir)) != nullptr) {
        string entryName = entry->d_name;
        if (entryName == "." || entryName == "..") continue;

        string fullPath = path + "/" + entryName;

        if (entryName == name) {
            cout << "Found: " << fullPath << endl;
        }

        struct stat st;
        stat(fullPath.c_str(), &st);
        if (S_ISDIR(st.st_mode)) {
            searchFile(fullPath, name);
        }
    }
    closedir(dir);
}

void showPermissions(const string &file) {
    struct stat st;
    if (stat(file.c_str(), &st) != 0) {
        perror("Cannot access file");
        return;
    }

    cout << "Permissions for " << file << ":\n";
    cout << ((st.st_mode & S_IRUSR) ? "r" : "-");
    cout << ((st.st_mode & S_IWUSR) ? "w" : "-");
    cout << ((st.st_mode & S_IXUSR) ? "x" : "-");
    cout << ((st.st_mode & S_IRGRP) ? "r" : "-");
    cout << ((st.st_mode & S_IWGRP) ? "w" : "-");
    cout << ((st.st_mode & S_IXGRP) ? "x" : "-");
    cout << ((st.st_mode & S_IROTH) ? "r" : "-");
    cout << ((st.st_mode & S_IWOTH) ? "w" : "-");
    cout << ((st.st_mode & S_IXOTH) ? "x" : "-");
    cout << endl;
}
