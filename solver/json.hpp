// Bộ đọc JSON tối thiểu, đủ cho định dạng đầu vào của đề.
#pragma once
#include <cstdlib>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

struct Json {
    enum T { Null, Num, Str, Arr, Obj } t = Null;
    double num = 0;
    std::string str;
    std::vector<Json> arr;
    std::map<std::string, Json> obj;
    const Json& operator[](const char* k) const {
        auto it = obj.find(k);
        if (it == obj.end()) throw std::runtime_error(std::string("thiếu khóa JSON: ") + k);
        return it->second;
    }
    bool has(const char* k) const { return obj.count(k) > 0; }
    static Json parse(const std::string& s) { size_t i = s.rfind("\xEF\xBB\xBF", 0) == 0 ? 3 : 0; return val(s, i); }

private:
    static void ws(const std::string& s, size_t& i) { while (i < s.size() && (s[i] == ' ' || s[i] == '\n' || s[i] == '\r' || s[i] == '\t')) i++; }
    static char at(const std::string& s, size_t i) { if (i >= s.size()) throw std::runtime_error("JSON bị cụt"); return s[i]; }
    static Json val(const std::string& s, size_t& i) {
        ws(s, i);
        Json r;
        char c = at(s, i);
        if (c == '{' || c == '[') {
            r.t = c == '{' ? Obj : Arr;
            char e = c == '{' ? '}' : ']';
            i++; ws(s, i);
            if (at(s, i) == e) { i++; return r; }
            while (true) {
                if (r.t == Obj) { Json k = val(s, i); ws(s, i); if (k.t != Str || at(s, i++) != ':') throw std::runtime_error("JSON sai"); r.obj[k.str] = val(s, i); }
                else r.arr.push_back(val(s, i));
                ws(s, i);
                char d = at(s, i++);
                if (d == e) return r;
                if (d != ',') throw std::runtime_error("JSON sai");
            }
        }
        if (c == '"') {
            r.t = Str; i++;
            while (at(s, i) != '"') { if (s[i] == '\\') r.str += s[i++]; r.str += at(s, i++); }  // giữ nguyên escape để in lại y hệt
            i++;
            return r;
        }
        const char* b = s.c_str() + i; char* e;
        r.num = std::strtod(b, &e);
        if (e != b) { r.t = Num; i += e - b; return r; }
        while (i < s.size() && isalpha((unsigned char)s[i])) i++, r.num = 0;  // true/false/null: không dùng tới
        if (s.c_str() + i == b) throw std::runtime_error("JSON sai");
        return r;
    }
};
