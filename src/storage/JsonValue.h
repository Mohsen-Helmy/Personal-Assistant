#pragma once
#include <map>
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>
#include <sstream>
#include <iomanip>
#include <iterator>

// Small self-contained JSON value/parser for this project's local data files.
class JsonValue {
public:
    enum class Type { Null, String, Object, Array };
    Type type = Type::Null;
    std::string stringValue;
    std::map<std::string, JsonValue> objectValue;
    std::vector<JsonValue> arrayValue;

    JsonValue() = default;
    JsonValue(const std::string& s) : type(Type::String), stringValue(s) {}
    JsonValue(const char* s) : JsonValue(std::string(s)) {}
    static JsonValue object() { JsonValue v; v.type = Type::Object; return v; }
    static JsonValue array() { JsonValue v; v.type = Type::Array; return v; }
    JsonValue& operator[](const std::string& key) { if(type!=Type::Object) throw std::runtime_error("JSON value is not an object"); return objectValue[key]; }
    const JsonValue& at(const std::string& key) const { auto i=objectValue.find(key); if(type!=Type::Object||i==objectValue.end()) throw std::runtime_error("Missing JSON field: "+key); return i->second; }
    std::string asString() const { if(type!=Type::String) throw std::runtime_error("JSON field is not a string"); return stringValue; }
    bool contains(const std::string& key) const { return type==Type::Object && objectValue.find(key)!=objectValue.end(); }
    bool isArray() const { return type==Type::Array; }
    bool isObject() const { return type==Type::Object; }
    std::vector<JsonValue>& items() { if(type!=Type::Array) throw std::runtime_error("JSON value is not an array"); return arrayValue; }
    const std::vector<JsonValue>& items() const { if(type!=Type::Array) throw std::runtime_error("JSON value is not an array"); return arrayValue; }
    std::string dump(int indent=4) const { std::ostringstream out; write(out,indent,0); return out.str(); }
    static JsonValue parse(const std::string& text) { Parser p(text); JsonValue v=p.value(); p.space(); if(!p.end()) throw std::runtime_error("Unexpected characters after JSON data"); return v; }
private:
    class Parser {
        const std::string& s; size_t p=0;
    public:
        explicit Parser(const std::string& x):s(x){}
        bool end()const{return p>=s.size();}
        void space(){while(p<s.size()&&std::isspace(static_cast<unsigned char>(s[p])))++p;}
        char take(){if(end())throw std::runtime_error("Unexpected end of JSON");return s[p++];}
        bool consume(char c){space();if(p<s.size()&&s[p]==c){++p;return true;}return false;}
        unsigned int hex4(){unsigned int value=0;for(int i=0;i<4;++i){char c=take();value<<=4;if(c>='0'&&c<='9')value|=c-'0';else if(c>='a'&&c<='f')value|=c-'a'+10;else if(c>='A'&&c<='F')value|=c-'A'+10;else throw std::runtime_error("Invalid JSON unicode escape");}return value;}
        void appendUtf8(std::string& out,unsigned int cp){if(cp<=0x7F)out+=static_cast<char>(cp);else if(cp<=0x7FF){out+=static_cast<char>(0xC0|(cp>>6));out+=static_cast<char>(0x80|(cp&0x3F));}else{out+=static_cast<char>(0xE0|(cp>>12));out+=static_cast<char>(0x80|((cp>>6)&0x3F));out+=static_cast<char>(0x80|(cp&0x3F));}}
        std::string str(){if(take()!='"')throw std::runtime_error("Expected JSON string");std::string o;while(true){char c=take();if(c=='"')break;if(c=='\\'){char e=take();switch(e){case '"':case '\\':case '/':o+=e;break;case 'b':o+='\b';break;case 'f':o+='\f';break;case 'n':o+='\n';break;case 'r':o+='\r';break;case 't':o+='\t';break;case 'u':{unsigned int cp=hex4();if(cp>=0xD800&&cp<=0xDBFF){if(take()!='\\'||take()!='u')throw std::runtime_error("Invalid JSON surrogate pair");unsigned int low=hex4();if(low<0xDC00||low>0xDFFF)throw std::runtime_error("Invalid JSON surrogate pair");cp=0x10000+((cp-0xD800)<<10)+(low-0xDC00);}if(cp>0xFFFF)throw std::runtime_error("Unsupported JSON code point");appendUtf8(o,cp);break;}default:throw std::runtime_error("Unsupported JSON escape");}}else{if(static_cast<unsigned char>(c)<0x20)throw std::runtime_error("Invalid JSON control character");o+=c;}}return o;}
        JsonValue value(){space();if(end())throw std::runtime_error("Empty JSON input");if(s[p]=='"')return JsonValue(str());if(s[p]=='{'){++p;JsonValue o=JsonValue::object();space();if(consume('}'))return o;do{space();if(end()||s[p]!='"')throw std::runtime_error("Expected object key");std::string k=str();if(!consume(':'))throw std::runtime_error("Expected colon");o[k]=value();}while(consume(','));if(!consume('}'))throw std::runtime_error("Expected closing brace");return o;}if(s[p]=='['){++p;JsonValue a=JsonValue::array();space();if(consume(']'))return a;do{a.items().push_back(value());}while(consume(','));if(!consume(']'))throw std::runtime_error("Expected closing bracket");return a;}if(s.compare(p,4,"null")==0){p+=4;return JsonValue();}throw std::runtime_error("Unsupported JSON value; expected string, object, array, or null");}
    };
    static void writeString(std::ostringstream& o,const std::string& s){o<<'"';for(unsigned char c:s){switch(c){case '"':o<<"\\\"";break;case '\\':o<<"\\\\";break;case '\n':o<<"\\n";break;case '\r':o<<"\\r";break;case '\t':o<<"\\t";break;default:if(c<0x20)o<<"\\u"<<std::hex<<std::setw(4)<<std::setfill('0')<<(int)c<<std::dec;else o<<(char)c;}}o<<'"';}
    void write(std::ostringstream& o,int n,int depth)const{if(type==Type::Null){o<<"null";return;}if(type==Type::String){writeString(o,stringValue);return;}const bool arr=type==Type::Array;const auto count=arr?arrayValue.size():objectValue.size();o<<(arr?'[':'{');if(count){for(size_t i=0;i<count;++i){o<<'\n'<<std::string((depth+1)*n,' ');if(arr)arrayValue[i].write(o,n,depth+1);else{auto it=objectValue.begin();std::advance(it,(long)i);writeString(o,it->first);o<<": ";it->second.write(o,n,depth+1);}if(i+1<count)o<<',';}o<<'\n'<<std::string(depth*n,' ');}o<<(arr?']':'}');}
};
