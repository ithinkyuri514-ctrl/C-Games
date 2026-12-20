#pragma once
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <stdexcept>
#include <string>

namespace sf::checks {
// One private directory per test, acquired before constructing any Game.
// Game reads the CRT environment (not just the Windows environment block).
class SaveSandbox {
    static constexpr auto key="SOULFORGE_SAVE_DIR";
    static std::string current() {
#ifdef _MSC_VER
        char* raw=nullptr;
        size_t size=0;
        if(_dupenv_s(&raw,&size,key)!=0)throw std::runtime_error("Cannot inspect save override");
        std::string value=raw?raw:"";
        std::free(raw);
        return value;
#else
        const char* value=std::getenv(key);
        return value?value:"";
#endif
    }
    static bool select(const std::string& value) noexcept {
#ifdef _WIN32
        return _putenv_s(key,value.c_str())==0;
#else
        return (value.empty()?unsetenv(key):setenv(key,value.c_str(),1))==0;
#endif
    }
    std::string previous=current();
    std::filesystem::path folder;
    bool retained=false;
public:
    SaveSandbox() {
        namespace fs=std::filesystem;
        auto home=fs::temp_directory_path();
        auto stamp=std::chrono::steady_clock::now().time_since_epoch().count();
        for(int i=0;i!=32;++i){
            folder=home/("Soulforge-check-"+std::to_string(stamp)+"-"+std::to_string(i));
            if(!fs::create_directory(folder))continue;
            try {
                if(select(folder.string())&&fs::path(current())==folder)return;
                throw std::runtime_error("Save isolation failed. Refusing to run.");
            } catch(...){
                select(previous);
                std::error_code ec;
                fs::remove(folder,ec);
                throw;
            }
        }
        throw std::runtime_error("Cannot allocate an isolated save folder");
    }
    SaveSandbox(const SaveSandbox&)=delete;
    SaveSandbox& operator=(const SaveSandbox&)=delete;
    const std::filesystem::path& path() const {return folder;}
    void keepForDiagnosis() {retained=true;}

    ~SaveSandbox() {
        select(previous);
        if(retained)return;
        // Never recurse or remove an unknown file, even in our own directory.
        namespace fs=std::filesystem;
        std::error_code ec;
        if(!fs::is_directory(fs::symlink_status(folder,ec)))return;
        for(auto name:{"soulforge.sav","soulforge-2.sav","soulforge-3.sav"}){
            for(auto suffix:{"",".tmp",".bak"})
                fs::remove(folder/(std::string(name)+suffix),ec);
        }
        fs::remove(folder/"settings.cfg",ec);
        fs::remove(folder,ec);
    }
};
}
