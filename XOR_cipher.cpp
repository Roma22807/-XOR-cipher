#include <iostream>
#include <memory>
#include <fcntl.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <bitset>
#include <vector>
off_t get_file_size(int fd) {
    return lseek(fd, 0, SEEK_END);
}
void print_bar(off_t total, off_t copied_bytes) {
    if (total <= 0) return;
    float percent = (static_cast<float>(copied_bytes) / total) * 100;
    if (percent > 100.0) percent = 100;
    std::cout << "\r[" << std::string(percent / 10, '#')
    << std::string(10 - percent / 10, '-') << "]"
    << std::flush;
}
int main(int argc, char* argv[]) {
if (argc < 4) {
    std::cerr << "ERROR: to short input\nExmaple: " << argv[0] << "[-h] / [-v] <source file> <copy file> <secret>\n";
    return 1;
}
bool verMode = false;
std::string secret, org, copy;
for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];
    if (arg == "-v") {
        verMode = true;
        std::cout << "Verbose mode: true\n";
    } else if (arg == "-h") {
        std::cout << "Help mode:\n";
        std::cout << "Usage: " << argv[0] << " [-h] / [-v] <source file> <copy file> <secret>\n";
        return 0;
    } else {
        if (org.empty()) {
            org = arg;
        } else if (copy.empty()){
            copy = arg;
        } else if (secret.empty()) {
            secret = arg;
        }
    }
}
if (org.empty() || copy.empty() || secret.empty()) {
    std::cerr << "ERROR: Missing source or destination or secret file\n";
    return 1;
}
int ORG_file = open(org.c_str(), O_RDONLY);
int COPY_file = open(copy.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0664);
int SE_file = open(secret.c_str(), O_RDONLY);
if (ORG_file == -1) {
    std::cerr << "ERROR: Invalid source file\n";
    return 1;
}
if (COPY_file == -1) {
    std::cerr << "ERROR: Invalid copy file\n";
    return 1;
}
if (SE_file == -1) {
    std::cerr << "ERROR: Invalid secret file\n";
    return 1;
}
std::vector<char> key_data;
const size_t key_buffer_size = 4096;
std::unique_ptr<char[]> key_buffer = std::make_unique<char[]>(key_buffer_size);
ssize_t key_bytes;
off_t total = get_file_size(ORG_file);
lseek(ORG_file, 0, SEEK_SET);
while ((key_bytes = read(SE_file, key_buffer.get(), key_buffer_size)) > 0) {
    key_data.insert(key_data.end(), key_buffer.get(), key_buffer.get() + key_bytes);
}
close(SE_file);
if (key_data.empty()) {
    std::cerr << "ERROR: secret file is empty\n";
    close(ORG_file);
    close(COPY_file);
    return 1;
}
size_t key_index = 0;
const size_t buffer_size = 4096;
std::unique_ptr<char[]> buffer = std::make_unique<char[]>(buffer_size);
ssize_t read_bytes;
off_t copied_bytes = 0;
while ((read_bytes = read(ORG_file, buffer.get(), buffer_size)) > 0) {
    for (ssize_t i = 0; i < read_bytes; i++) {
        buffer[i] ^= key_data[key_index % key_data.size()];
        key_index++;
    }
    ssize_t written = write(COPY_file, buffer.get(), read_bytes);
    if (written != read_bytes) {
        std::cerr << "ERROR: problem with copy files\n";
        close(ORG_file);
        close(COPY_file);
        return 1;
    }
    copied_bytes += written;
    if (verMode) {
        print_bar(total, copied_bytes);
    }
}
if (read_bytes == -1) {
    std::cerr << "ERROR: problem with read files\n";
    close(ORG_file);
    close(COPY_file);
    return 1;
}
if (verMode) {
    std::cout << "The file was successfully copied with XOR\n";
}
close(ORG_file);
close(COPY_file);
return 0;
}
