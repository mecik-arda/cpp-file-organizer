#include <iostream>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <algorithm>

namespace fs = std::filesystem;

std::string get_category(const std::string& ext) {
    static const std::unordered_map<std::string, std::string> categories = {
        {".jpg", "Images"}, {".jpeg", "Images"}, {".png", "Images"}, {".gif", "Images"}, {".bmp", "Images"},
        {".mp3", "Music"}, {".wav", "Music"}, {".flac", "Music"}, {".aac", "Music"},
        {".mp4", "Videos"}, {".avi", "Videos"}, {".mkv", "Videos"}, {".mov", "Videos"},
        {".pdf", "Documents"}, {".doc", "Documents"}, {".docx", "Documents"}, {".txt", "Documents"}, {".xlsx", "Documents"}, {".pptx", "Documents"},
        {".zip", "Archives"}, {".rar", "Archives"}, {".7z", "Archives"}, {".tar", "Archives"}, {".gz", "Archives"},
        {".exe", "Executables"}, {".msi", "Executables"}, {".bat", "Executables"}, {".sh", "Executables"},
        {".c", "Code"}, {".cpp", "Code"}, {".h", "Code"}, {".py", "Code"}, {".java", "Code"}, {".js", "Code"}, {".html", "Code"}, {".css", "Code"}
    };

    std::string lower_ext = ext;
    std::transform(lower_ext.begin(), lower_ext.end(), lower_ext.begin(), ::tolower);

    auto it = categories.find(lower_ext);
    if (it != categories.end()) {
        return it->second;
    }
    return "Misc";
}

int main(int argc, char* argv[]) {
    std::string current_exec_name = fs::path(argv[0]).filename().string();
    std::string source_code_name = "file_organizer.cpp";

    try {
        for (const auto& entry : fs::directory_iterator(".")) {
            if (entry.is_regular_file()) {
                std::string filename = entry.path().filename().string();

                if (filename == current_exec_name || filename == source_code_name) {
                    continue;
                }

                if (entry.path().has_extension()) {
                    std::string ext = entry.path().extension().string();
                    std::string category = get_category(ext);

                    if (!fs::exists(category)) {
                        fs::create_directory(category);
                    }

                    fs::path target_path = fs::path(category) / filename;

                    try {
                        fs::rename(entry.path(), target_path);
                        std::cout << "[+] Moved: " << filename << " -> " << category << "/" << filename << std::endl;
                    }
                    catch (const fs::filesystem_error& e) {
                        std::cerr << "[-] Error moving " << filename << ": " << e.what() << std::endl;
                    }
                }
            }
        }
    }
    catch (const fs::filesystem_error& e) {
        std::cerr << "[-] Filesystem error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}