#pragma once
#include <iostream>

class MyString
{
private:
	int _length;
	char* _str;

	int GetCharArrayLength(const char* str);

	static char ToLower(char c);
	static char ToUpper(char c);

	static bool IsSpace(char c);
public:
	MyString();
	MyString(const char* str);
	MyString(const MyString& other);
	MyString(MyString&& other);

	~MyString();

	int GetLength();

	MyString& operator=(const MyString& other);

	MyString operator+(const MyString& other);
	MyString& operator+=(const MyString& other);

	bool operator==(const MyString& other);
	bool operator!=(const MyString& other);

	char& operator[](int index);

	void CopyToCharArray(char** str);

	MyString GetSubStr(int startIndex);
	MyString GetSubStr(int startIndex, int length);

	bool IsEmpty();
	MyString Empty();

	MyString ToUpperCase();
	MyString ToLowerCase();

	MyString Trim(char trimChar = ' ');
	MyString Reverse();

	enum CaseSensitivityTypes : unsigned char
	{
		CaseSensitive,
		CaseInsensitive,
	};

	int FirstIndexOf(char c, CaseSensitivityTypes caseSensitivity = CaseSensitivityTypes::CaseSensitive);
	int LastIndexOf(char c, CaseSensitivityTypes caseSensitivity = CaseSensitivityTypes::CaseSensitive);

	friend std::ostream& operator<<(std::ostream& out, const MyString& str);
	friend std::istream& operator>>(std::istream& in, MyString& str);
};