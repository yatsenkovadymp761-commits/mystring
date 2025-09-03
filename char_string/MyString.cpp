#include "MyString.h"

//==========private functions==========

int MyString::GetCharArrayLength(const char* str)
{
	int i = 0;
	while (str[i] != '\0') ++i;
	return i;
}

char MyString::ToLower(char c)
{
	if ((int)c >= 65 && (int)c <= 90)
		return (char)((int)c + 32);

	return c;
}

char MyString::ToUpper(char c)
{
	if ((int)c >= 97 && (int)c <= 122)
		return (char)((int)c - 32);

	return c;
}

bool MyString::IsSpace(char c)
{
	return (c == '\n' || c == '\t' || c == '\r' || c == '\v' || c == '\f');
}

//============Constructors============

MyString::MyString()
{
	_str = nullptr;
	_length = 0;
}

MyString::MyString(const char* other)
{
	this->_length = GetCharArrayLength(other);
	this->_str = new char[_length + 1];

	for (int i = 0; i < _length; ++i)
	{
		this->_str[i] = other[i];
	}

	this->_str[_length] = '\0';
}

MyString::MyString(const MyString& other)
{
	this->_length = other._length;
	this->_str = new char[_length + 1];

	for (int i = 0; i < _length; ++i)
	{
		this->_str[i] = other._str[i];
	}

	this->_str[_length] = '\0';
}

MyString::MyString(MyString&& other)
{
	this->_length = other._length;
	this->_str = other._str;
	other._str = nullptr;
}

//=============Destructor=============

MyString::~MyString()
{
	delete[] this->_str;
}

//===========Length getter===========

int MyString::GetLength()
{
	return this->_length;
}

//=======Operators overloading=======

MyString& MyString::operator=(const MyString& other)
{
	if (this->_str != nullptr)
		delete[] this->_str;

	this->_length = other._length;
	this->_str = new char[_length + 1];

	for (int i = 0; i < _length; ++i)
	{
		this->_str[i] = other._str[i];
	}

	this->_str[_length] = '\0';

	return *this;
}

MyString MyString::operator+(const MyString& other)
{
	MyString newStr;
	newStr._length = this->_length + other._length;

	newStr._str = new char[newStr._length + 1];

	int i = 0;
	for (; i < this->_length; ++i)
	{
		newStr._str[i] = this->_str[i];
	}

	for (int j = 0; j < other._length && i < newStr._length; ++j, ++i)
	{
		newStr._str[i] = other._str[j];
	}

	newStr._str[newStr._length] = '\0';

	return newStr;
}

MyString& MyString::operator+=(const MyString& other)
{
	return operator=(operator+(other));
}


bool MyString::operator==(const MyString& other)
{
	if (this->_length != other._length)
		return false;

	for (int i = 0; i < _length; ++i)
		if (this->_str[i] != other._str[i])
			return false;

	return true;
}

bool MyString::operator!=(const MyString& other)
{
	return !(this->operator==(other));
}


char& MyString::operator[](int index)
{
	if (index < 0 || index >= this->_length)
		throw std::exception("Error index value!");

	return this->_str[index];
}

//========Additional functions========

void MyString::CopyToCharArray(char** str)
{
	*str = new char[this->_length + 1];

	for (int i = 0; i < _length; ++i)
	{
		(*str)[i] = this->_str[i];
	}

	(*str)[_length] = '\0';
}

MyString MyString::GetSubStr(int startIndex)
{
	return GetSubStr(startIndex, this->_length - startIndex);
}

MyString MyString::GetSubStr(int startIndex, int length)
{
	MyString newStr;

	newStr._length = length;
	newStr._str = new char[newStr._length + 1];

	if (startIndex < 0 || startIndex >= this->_length || length < 1 || startIndex + length > this->_length)
		return newStr.Empty();

	for (int i = 0; i < length; ++i)
	{
		newStr._str[i] = this->_str[i + startIndex];
	}

	newStr._str[newStr._length] = '\0';

	return newStr;
}

bool MyString::IsEmpty()
{
	return _length == 0;
}

MyString MyString::Empty()
{
	this->_length = 0;
	delete[] this->_str;
	this->_str = new char[_length + 1];
	this->_str[_length] = '\0';
	return *this;
}

MyString MyString::ToUpperCase()
{
	MyString newStr;
	newStr._length = this->_length;
	newStr._str = new char[_length + 1];

	for (int i = 0; i < _length; ++i)
	{
		newStr._str[i] = ToUpper(_str[i]);
	}

	newStr._str[_length] = '\0';

	return newStr;
}

MyString MyString::ToLowerCase()
{
	MyString newStr;
	newStr._length = this->_length;
	newStr._str = new char[_length + 1];

	for (int i = 0; i < _length; ++i)
	{
		newStr._str[i] = ToLower(_str[i]);
	}

	newStr._str[_length] = '\0';

	return newStr;
}

MyString MyString::Trim(char trimChar)
{
	MyString newStr;

	int firstContentIndex = -1, lastContentIndex = -1;

	for (int i = 0; i < _length; ++i)
	{
		if (_str[i] != trimChar)
		{
			firstContentIndex = i;
			break;
		}
	}

	if (firstContentIndex == -1)
		return newStr.Empty();
	
	for (int i = _length - 1; i >= firstContentIndex; --i)
	{
		if (_str[i] != trimChar)
		{
			lastContentIndex = i;
			break;
		}
	}

	newStr._length = lastContentIndex - firstContentIndex + 1;
	newStr._str = new char[newStr._length + 1];

	for (int i = 0; i < newStr._length; ++i)
	{
		newStr._str[i] = this->_str[i + firstContentIndex];
	}

	newStr._str[newStr._length] = '\0';

	return newStr;
}

MyString MyString::Reverse()
{
	if (_length > 1)
	{
		MyString newStr;
		newStr._length = this->_length;
		newStr._str = new char[_length + 1];

		for (int i = 0; i < _length; ++i)
		{
			newStr._str[i] = this->_str[_length - i - 1];
		}

		newStr._str[_length] = '\0';

		return newStr;
	}
	
	return *this;
}

int MyString::FirstIndexOf(char c, CaseSensitivityTypes caseSensitivity)
{
	MyString str = *this;

	if (caseSensitivity == CaseSensitivityTypes::CaseInsensitive)
	{
		c = ToLower(c);
		str = this->ToLowerCase();
	}

	for (int i = 0; i < _length; ++i)
		if (str[i] == c)
			return i;
	
	return -1;
}

int MyString::LastIndexOf(char c, CaseSensitivityTypes caseSensitivity)
{
	MyString str = *this;

	if (caseSensitivity == CaseSensitivityTypes::CaseInsensitive)
	{
		c = ToLower(c);
		str = this->ToLowerCase();
	}

	for (int i = _length - 1; i >= 0; --i)
		if (str[i] == c)
			return i;

	return -1;
}

//======Input / Output functions======

std::ostream& operator<<(std::ostream& out, const MyString& str) 
{
	out << str._str;
	return out;
}

std::istream& operator>>(std::istream& in, MyString& str) 
{
	delete[] str._str;
	str._length = 0;

	int capacity = 16;
	str._str = new char[capacity];

	char ch;
	while (in.get(ch) && !MyString::IsSpace(ch))
	{
		if (str._length + 1 >= capacity) {
			capacity *= 2;
			char* newStr = new char[capacity];

			for (int i = 0; i < str._length; ++i)
			{
				newStr[i] = str._str[i];
			}

			delete[] str._str;
			str._str = newStr;
		}
		str._str[str._length++] = ch;
	}

	str._str[str._length] = '\0';

	int size = str._length + 1;
	char* temp = new char[size];

	for (int i = 0; i < size; ++i)
	{
		temp[i] = str._str[i];
	}

	delete[] str._str;
	str._str = temp;
	temp = nullptr;

	return in;
}