#include "enc_review.hpp"
#include "digest.hpp"

#include <archive.h>
#include <archive_entry.h>
#include <nlohmann/json.hpp>
#include <array>
#include <cstdint>
#include <memory>
#include <set>
#include <stdexcept>

namespace bbnpack {
std::string encReview(const std::filesystem::path& file) {
    using Json=nlohmann::json;
    std::unique_ptr<archive,decltype(&archive_read_free)> zip(archive_read_new(),archive_read_free);
    auto fail=[&]() { throw std::runtime_error("Cannot review NOAA exchange set "+file.filename().string()); };
    if (!zip || archive_read_support_format_zip_seekable(zip.get())!=ARCHIVE_OK ||
        archive_read_open_filename(zip.get(),file.c_str(),65536)!=ARCHIVE_OK) fail();
    Json members=Json::object();
    archive_entry* entry{};
    std::uint64_t total=0;
    bool base=false;
    std::array<char,65536> buffer;
    for (;;) {
        int rc=archive_read_next_header(zip.get(),&entry);
        if (rc==ARCHIVE_EOF) break;
        if (rc!=ARCHIVE_OK || archive_entry_filetype(entry)!=AE_IFREG ||
            archive_entry_is_encrypted(entry) || !archive_entry_pathname(entry)) fail();
        const std::string path=archive_entry_pathname(entry);
        if (path.empty() || path.size()>1024 || members.contains(path) || members.size()>=8192) fail();
        const auto size=archive_entry_size(entry);
        if (size<0 || size>(1LL<<30) || (total+=size)>(2ULL<<30)) fail();
        Digest hash;
        std::set<std::string> flags;
        std::string tail;
        std::int64_t bytes=0;
        for (;;) {
            const auto n=archive_read_data(zip.get(),buffer.data(),buffer.size());
            if (n<0 || (bytes+=n)>size) fail();
            if (!n) break;
            hash.add(buffer.data(),n);
            // Include binary S-57 records and cross-buffer matches. These
            // hints help reviewers triage files and never confer permission.
            tail.append(buffer.data(),n);
            for (std::size_t i=tail.size()-n;i<tail.size();++i)
                if (tail[i]>='A' && tail[i]<='Z') tail[i]+='a'-'A';
            for (auto key:{"copyright","licence","license","permission","redistribut",
                           "reproduction","rights reserved","proprietary","third party","\xc2\xa9"})
                if (tail.find(key)!=tail.npos) flags.insert(*key=='\xc2' ? "copyright-symbol" : key);
            if (tail.size()>32) tail.erase(0,tail.size()-32);
        }
        if (bytes!=size) fail();
        if (path.ends_with(".000")) base=true;
        members[path]={{"bytes",size},{"sha256",hash.finish()},{"flags",flags}};
    }
    if (!base || archive_read_close(zip.get())!=ARCHIVE_OK) fail();
    return members.dump();
}
}
