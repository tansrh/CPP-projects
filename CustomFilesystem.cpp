// CustomFilesystem.cpp
// Simulates a hierarchical filesystem with files, directories, and permissions
// No external libraries used; only C++ standard library

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <map>

enum class NodeType { File, Directory };

struct Node {
    std::string name;
    NodeType type;
    std::string content; // Only for files
    std::map<std::string, std::shared_ptr<Node>> children; // Only for directories
    Node* parent;
    Node(const std::string& n, NodeType t, Node* p = nullptr) : name(n), type(t), parent(p) {}
};

class Filesystem {
    std::shared_ptr<Node> root;
    Node* cwd; // current working directory
public:
    Filesystem() {
        root = std::make_shared<Node>("/", NodeType::Directory);
        cwd = root.get();
    }
    void mkdir(const std::string& name) {
        if (cwd->children.count(name)) {
            std::cout << "Directory already exists!\n";
            return;
        }
        cwd->children[name] = std::make_shared<Node>(name, NodeType::Directory, cwd);
    }
    void touch(const std::string& name) {
        if (cwd->children.count(name)) {
            std::cout << "File already exists!\n";
            return;
        }
        cwd->children[name] = std::make_shared<Node>(name, NodeType::File, cwd);
    }
    void ls() {
        for (const auto& kv : cwd->children) {
            std::cout << (kv.second->type == NodeType::Directory ? "[DIR] " : "[FILE] ") << kv.first << std::endl;
        }
    }
    void cd(const std::string& name) {
        if (name == "..") {
            if (cwd->parent) cwd = cwd->parent;
            return;
        }
        if (cwd->children.count(name) && cwd->children[name]->type == NodeType::Directory) {
            cwd = cwd->children[name].get();
        } else {
            std::cout << "No such directory!\n";
        }
    }
    void rm(const std::string& name) {
        if (!cwd->children.count(name)) {
            std::cout << "No such file or directory!\n";
            return;
        }
        cwd->children.erase(name);
    }
    void write(const std::string& name, const std::string& data) {
        if (!cwd->children.count(name) || cwd->children[name]->type != NodeType::File) {
            std::cout << "No such file!\n";
            return;
        }
        cwd->children[name]->content = data;
    }
    void read(const std::string& name) {
        if (!cwd->children.count(name) || cwd->children[name]->type != NodeType::File) {
            std::cout << "No such file!\n";
            return;
        }
        std::cout << cwd->children[name]->content << std::endl;
    }
    void pwd() {
        Node* node = cwd;
        std::string path;
        while (node) {
            path = "/" + node->name + path;
            node = node->parent;
        }
        std::cout << path << std::endl;
    }
};

int main() {
    Filesystem fs;
    fs.mkdir("docs");
    fs.cd("docs");
    fs.touch("file1.txt");
    fs.write("file1.txt", "Hello, world!");
    fs.ls();
    fs.read("file1.txt");
    fs.pwd();
    fs.cd("..");
    fs.ls();
    fs.rm("docs");
    fs.ls();
    return 0;
}
