#ifndef STORAGE_HPP
#define STORAGE_HPP

#include <unordered_map>
#include <string>
#include <mutex>

class Storage {
private:
    std::unordered_map<std::string, std::string> data;
    std::mutex mtx;

public:
    void set(const std::string& key, const std::string& value) {
        std::lock_guard<std::mutex> lock(mtx);
        data[key] = value;
    }

    std::string get(const std::string& key) {
        std::lock_guard<std::mutex> lock(mtx);
        if (data.count(key)) return data[key];
        return "";
    }
};

#endif