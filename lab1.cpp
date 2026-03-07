//
// Created by danil on 20.02.2026.
//

#include<iostream>


class String {
    private:
        char *str;
        size_t length=0;

    public:
    String() {
        length=0;
    }

    String (const String& rhs) {
        length = rhs.length;
        str = new char[length];
        std::copy(rhs.str, rhs.str + length, str);
    }

    String (const char* data) {
        while (*(data+length) != '\0') {
            length++;
        }
        str = new char[length];
        std::copy(data, data + length, str);
    }

    String (String&& rhs) {
        std::cout<<"Move constructor"<<std::endl;
        length = rhs.length;
        str = rhs.str;
        rhs.length = 0;
        rhs.str = nullptr;
    }

    ~String() {
        delete[] str;
    }

    String& operator= (const String& rhs) {
        if (&rhs!=this) {
            delete[] str;
            length = rhs.length;
            str = new char[length];
            std::copy(rhs.str, rhs.str + length, str);
        }
        return *this;
    }

    String& operator+=(const String& rhs) {
        char* temp = new char[length+rhs.length];
        std::copy(str, str + length, temp);
        std::copy(rhs.str, rhs.str + rhs.length, temp+length);
        length += rhs.length;
        delete[] str;
        str=temp;
        return *this;
    }

    String& operator*=(unsigned int m) {
        char* temp = new char[length*m];
        for (int i=0; i<m; i++) {
            std::copy(str, str + length, temp+i*length);
        }
        length *= m;
        delete[] str;
        str=temp;
        return *this;
    }

    bool operator==(const String& rhs) const {
        if (length != rhs.length) return false;
        for (int i=0; i<length; i++) {
            if (*(str+i) != *(rhs.str+i)) return false;
        }
        return true;
    }

    bool operator<(const String& rhs) const {
        if (*this==rhs) return false;
        for (int i=0; i<std::min(length,rhs.length); i++) {
            if (*(str+i) < *(rhs.str+i)) return true;
            if (*(str+i) > *(rhs.str+i)) return false;
        }
        if (length < rhs.length) return true;
        return false;
    }

    long long Find (const String& substr) const {
        if (length<substr.length) return -1;
        bool found;
        for (int i=0; i<=length-substr.length; i++) {
            found=true;
            for (int j=0; j<substr.length; j++) {
                if (*(str+i+j) != *(substr.str+j)) {found=false;break;}
            }
            if (found) return i;
        }
        return -1;
    }

    void Replace(char oldSymbol, char newSymbol) {
        for (int i=0; i<length; i++) {
            if (*(str+i) == oldSymbol) {*(str+i) = newSymbol;}
        }
    }

    size_t Size() const {
        return length;
    }

    bool Empty() const {
        return length==0;
    }

    char operator[](size_t index) const {
        return str[index];
    }

    char& operator[](size_t index) {
        return str[index];
    }

    void RTrim(char symbol) {
        for (int i=length-1; i>=0; i--) {
            if (*(str+i)==symbol) length--;
            else break;
        }
        char* temp = new char[length];
        std::copy(str, str + length, temp);
        delete[] str;
        str=temp;
    }

    void LTrim(char symbol) {
        size_t shift=0;
        for (int i=0; i<length; i++) {
            if (*(str+i)==symbol) shift++;
            else break;
        }
        length-=shift;
        char* temp = new char[length];
        std::copy(str + shift, str + shift + length, temp);
        delete[] str;
        str=temp;
    }

    void swap(String& oth) {
        char* temp_str = str;
        int temp_length = length;
        str = oth.str;
        length = oth.length;
        oth.str = temp_str;
        oth.length = temp_length;
    }
    friend std::ostream& operator<<(std::ostream& os, const String& Str) {
        for (int i=0; i<Str.length; i++) {
            os << *(Str.str+i);
        }
        return os;
    }
};


String operator+(const String& a, const String& b) {
    char* temp=new char[a.Size()+b.Size()+1];
    for (int i=0; i<a.Size(); i++) *(temp+i)=a[i];
    for (int i=a.Size(); i<a.Size()+b.Size(); i++) *(temp+i)=b[i-a.Size()];
    temp[a.Size()+b.Size()]='\0';
    return String(temp);
}

String operator*(const String& a, unsigned int b) {
    char* temp=new char[a.Size()*b+1];
    for (int i=0;i<b;i++) {
        for (int j=0;j<a.Size();j++) {
            *(temp+j+a.Size()*i)=a[j];
        }
    }
    temp[a.Size()*b]='\0';
    return String(temp);
}

bool operator!=(const String& a, const String& b) {
    return !(a==b);
}

bool operator>(const String& a, const String& b){
    if (a==b) return false;
    return !(a<b);
}

int main() {
    String str1;
    String str2="text";
    String str3=str2;
    str1=str3;
    str1+=str2;
    std::cout<<str1<<" "<<str2<<" "<<str3<<std::endl;
    str2*=2;
    if (str1==str2) std::cout<<str1<<"=="<<str2<<std::endl;
    String str4="aab";
    if (str4<str1) std::cout<<str4<<"<"<<str1<<std::endl;
    String str5="ab";
    std::cout<<str5<<" is on "<<str4.Find(str5)<<" position in "<<str4<<std::endl;
    str4.Replace('a','c');
    std::cout<<str5<<" is on "<<str4.Find(str5)<<" position in "<<str4<<std::endl;
    std::cout<<str1<<" is "<<str1.Size()<<" symbols long"<<std::endl;
    if (String("").Empty()) std::cout<<"'' is Empty"<<std::endl;
    if (!str1.Empty()) std::cout<<str1<<" is not Empty"<<std::endl;
    std::cout<<"2nd symbol in "<<str1<<" is "<< str1[1]<<std::endl;
    str1[1]='W';
    std::cout<<"now 2nd symbol in "<<str1<<" is "<< str1[1]<<std::endl;
    String str6="___hello++";
    std::cout<<"before trim: "<<str6<<std::endl;
    str6.RTrim('+');
    std::cout<<"after right trim: "<<str6<<std::endl;
    str6.LTrim('_');
    std::cout<<"after left trim: "<<str6<<std::endl;
    std::cout<<"before swap: "<<str6<<" "<< str1<<std::endl;
    str6.swap(str1);
    std::cout<<"after swap: "<<str6<<" "<< str1<<std::endl;
    std::cout<<str1<<" + "<<str6<<" = "<<str1+str6<<std::endl;
    std::cout<<str4<<" * 3 = "<<str4*3<<std::endl;
    if (str1!=str6) std::cout<<str1<<" != "<<str6<<std::endl;
    if (str1>str4) std::cout<<str1<<" > "<<str4<<std::endl;
}