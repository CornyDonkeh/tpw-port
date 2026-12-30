#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include "sha256.h"
using tpw::assets::Sha256; using tpw::assets::Sha256Digest;
struct ManifestRecord { const char* dest; uint64_t size; Sha256Digest digest; };
std::string Lower(std::string s){for(char& c:s) if(c>='A'&&c<='Z')c+=32;return s;}
bool Accepts(const ManifestRecord& r,uint64_t n,const Sha256Digest& h){return n==r.size&&h==r.digest;}
bool CustomizedWad(const std::string& path, const ManifestRecord& r, uint64_t size) {
    if (Lower(r.dest).size() < 4 || Lower(r.dest).substr(Lower(r.dest).size()-4) != ".wad") return false;
    std::ifstream record(path + ".sam-edits.txt", std::ios::binary);
    std::string tag, originalHex, editedHex, extra;
    uint64_t originalSize = 0, editedSize = 0;
    if (!(record >> tag >> originalSize >> originalHex >> editedSize >> editedHex) ||
        (record >> extra) || tag != "SAM_EDITS_V1" || editedSize != size || originalHex.size() != 64 || editedHex.size() != 64) return false;
    Sha256Digest original;
    auto nibble = [](char c) -> int { if(c>='0'&&c<='9') return c-'0'; if(c>='a'&&c<='f') return c-'a'+10; return -1; };
    for (size_t i=0;i<32;++i) {
        int hi=nibble(originalHex[2*i]), lo=nibble(originalHex[2*i+1]);
        if(hi<0 || lo<0 || nibble(editedHex[2*i])<0 || nibble(editedHex[2*i+1])<0) return false;
        original.bytes[i]=static_cast<uint8_t>(hi*16+lo);
    }
    if (!Accepts(r, originalSize, original)) return false;
    FILE* file = std::fopen(path.c_str(), "rb");
    if (!file) return false;
    Sha256 hash; uint8_t buffer[65536]; size_t count; uint64_t read=0;
    while ((count=std::fread(buffer,1,sizeof buffer,file)) != 0) { hash.Update(buffer,count); read+=count; }
    const bool ok=!std::ferror(file); std::fclose(file);
    return ok && read==size && hash.Final().Hex()==editedHex;
}


#define CHECK(x) do {if(!(x)){std::fprintf(stderr,"Failed line %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(){
 auto dir=std::filesystem::temp_directory_path()/"tpw-local-wad-validation-test";std::filesystem::create_directories(dir);
 auto file=dir/"test.wad"; std::string original="original archive",edited="authorized SAM edits";
 ManifestRecord record{"data/levels/jungle/shops/test.wad",original.size(),Sha256::Of(original.data(),original.size())};
 auto write=[&](const std::string& bytes){std::ofstream f(file,std::ios::binary);f<<bytes;};
 auto authorize=[&](const std::string& oldHash,const std::string& newHash){std::ofstream f(file.string()+".sam-edits.txt");f<<"SAM_EDITS_V1 "<<original.size()<<" "<<oldHash<<" "<<edited.size()<<" "<<newHash<<"\n";};
 write(edited);CHECK(!CustomizedWad(file.string(),record,edited.size()));
 auto eh=Sha256::Of(edited.data(),edited.size()).Hex();authorize(record.digest.Hex(),eh);CHECK(CustomizedWad(file.string(),record,edited.size()));
 write(edited+"tampered");CHECK(!CustomizedWad(file.string(),record,edited.size()));
 write(edited);authorize(std::string(64,'0'),eh);CHECK(!CustomizedWad(file.string(),record,edited.size()));
 authorize(record.digest.Hex(),std::string(64,'x'));CHECK(!CustomizedWad(file.string(),record,edited.size()));
 authorize(record.digest.Hex(),eh);CHECK(!CustomizedWad(file.string(),record,edited.size()+1));
 record.dest="data/settings.sam";CHECK(!CustomizedWad(file.string(),record,edited.size()));
 std::filesystem::remove(file);std::filesystem::remove(file.string()+".sam-edits.txt");std::filesystem::remove(dir);
 std::puts("PASS: exact authorized WAD accepted; missing/malformed authorization, wrong original, tampering, size mismatch and non-WAD rejected.");
}
