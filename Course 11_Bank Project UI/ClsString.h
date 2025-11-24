#pragma once
#include <iostream>
#include <String>
#include <vector>

using namespace std;

class ClsString
{

	string _Value;


public:

	ClsString()
	{

		_Value = "";

	}

	ClsString(string st)
	{

		_Value = st;

	}

	void SetValue(string st)
	{

		_Value = st;

	}

	string GetValue()
	{

		return _Value;

	}

	__declspec(property(get = GetValue, put = SetValue)) string Value;

	static short Length(string st)
	{

		return st.length();

	}

	short Length()
	{

		return Length(_Value);

	}

	static void PrintFirstLetterInWords(string Name)
	{
		if (Name[0] != ' ')
		{
			cout << Name[0] << endl;
		}


		for (int x = 1; x < Name.size(); x++)
		{

			if (Name[x - 1] == ' ')
			{

				cout << Name[x] << endl;

			}

		}

	}

	void PrintFirstLetterInWords()
	{

		PrintFirstLetterInWords(_Value);

	}

	static char InvertedLetterCase(char& Char)
	{

		return isupper(Char) ? tolower(Char) : toupper(Char);

	}

	static bool isVowel(char Char1)
	{

		return ((tolower(Char1) == 'a') || (tolower(Char1) == 'e') || (tolower(Char1) == 'o') || (tolower(Char1) == 'i') || (tolower(Char1) == 'u'));

	}

	static void UpperFirstLetter(string& Name)
	{
		if (Name[0] != ' ')
		{
			Name[0] = toupper(Name[0]);
		}


		for (int x = 1; x < Name.size(); x++)
		{

			if (Name[x - 1] == ' ')
			{

				Name[x] = toupper(Name[x]);

			}

		}

	}

	void UpperFirstLetter()
	{

		UpperFirstLetter(_Value);

	}

	static void LowerFirstLetter(string& Name)
	{
		if (Name[0] != ' ')
		{
			Name[0] = tolower(Name[0]);
		}


		for (int x = 1; x < Name.size(); x++)
		{

			if (Name[x - 1] == ' ')
			{

				Name[x] = tolower(Name[x]);

			}

		}

	}

	void LowerFirstLetter()
	{

		LowerFirstLetter(_Value);

	}

	static void UpperAllLetters(string& Name)
	{

		for (int x = 0; x < Name.size(); x++)
		{

			Name[x] = toupper(Name[x]);

		}

	}

	void UpperAllLetters()
	{

		UpperAllLetters(_Value);

	}

	static void LowerAllLetters(string& Name)
	{

		for (int x = 0; x < Name.size(); x++)
		{

			Name[x] = tolower(Name[x]);

		}

	}

	void LowerAllLetters()
	{

		LowerAllLetters(_Value);

	}

	static void InvertedAllLetter(string& Name)
	{

		for (int x = 0; x < Name.size(); x++)
		{

			Name[x] = InvertedLetterCase(Name[x]);

		}

	}

	void InvertedAllLetter()
	{

		InvertedAllLetter(_Value);

	}

	static short CountCapitalLetters(string String1)
	{

		short counter = 0;

		for (int x = 0; x < String1.length(); x++)
		{

			if (isupper(String1[x]))
			{

				counter++;

			}

		}

		return counter;

	}

	short CountCapitalLetters()
	{

		return CountCapitalLetters(_Value);

	}

	static short CountSmallLetters(string String1)
	{

		short counter = 0;

		for (int x = 0; x < String1.length(); x++)
		{

			if (islower(String1[x]))
			{

				counter++;

			}

		}

		return counter;

	}

	short CountSmallLetters()
	{

		return CountSmallLetters(_Value);

	}

	static short CountSpecificLetter(string String1, char CharToCount, bool MatchCase = true)
	{

		short counter = 0;

		for (short x = 0; x < String1.length(); x++)
		{

			if (String1[x] == CharToCount && MatchCase)
			{

				counter++;

			}
			else if (((toupper(String1[x]) == CharToCount) || (tolower(String1[x])) == CharToCount) && MatchCase == false)
			{

				counter++;

			}
		}

		return counter;

	}

	short CountSpecificLetter(char CharToCount, bool MatchCase = true)
	{

		return CountSpecificLetter(_Value, CharToCount, MatchCase);

	}

	static short CountVowel(string string1)
	{

		short Counter = 0;

		for (short x = 0; x < string1.length(); x++)
		{

			if (isVowel(string1[x]))
				Counter++;

		}

		return Counter;

	}

	short CountVowel()
	{

		return CountVowel(_Value);

	}

	static void PrintVowel(string string1)
	{

		short Counter = 0;

		for (short x = 0; x < string1.length(); x++)
		{

			if (isVowel(string1[x]))
				cout << string1[x] << "  ";

		}


	}

	void PrintVowel()
	{

		PrintVowel(_Value);

	}

	static void PrintEachWordInString(string St1)
	{

		string delim = " ";
		cout << "\nyour string words are: \n\n";
		short pos = 0;
		string Word;

		while ((pos = St1.find(delim)) != std::string::npos)
		{

			Word = St1.substr(0, pos);

			if (Word != "")
			{

				cout << Word << endl;

			}

			St1.erase(0, pos + delim.length());
		}

		if (St1 != "")
		{

			cout << St1 << endl;

		}

	}

	void PrintEachWordInString()
	{

		PrintEachWordInString(_Value);

	}

	static short CountWordInString(string St1)
	{

		short Counter = 0;

		string delim = " ";
		short pos = 0;
		string Word;

		while ((pos = St1.find(delim)) != std::string::npos)
		{

			Word = St1.substr(0, pos);

			if (Word != "")
			{

				Counter++;

			}

			St1.erase(0, pos + delim.length());
		}

		if (St1 != "")
		{

			Counter++;

		}

		return Counter;

	}

	short CountWordInString()
	{

		CountWordInString(_Value);

	}

	static vector <string> Split(string St1, string delim = " ")
	{
		vector <string> Words;
		short pos = 0;
		string word;

		while ((pos = St1.find(delim)) != std::string::npos)
		{
			word = St1.substr(0, pos);
			if (word != delim && word != "")
			{

				Words.push_back(word);

			}

			St1.erase(0, pos + delim.length());

		}

		if (St1 != delim)
		{

			Words.push_back(St1);

		}

		return Words;
	}

	vector <string> Split(string Delim = " ")
	{

		return Split(_Value, Delim);

	}

	static string TrimLift(string St1)
	{

		for (int x = 0; x < St1.length(); x++)
		{

			if (St1[x] != ' ')
			{

				return St1.erase(0, x);

			}

		}

	}

	void TrimLift()
	{

		_Value = TrimLift(_Value);

	}

	static string TrimRight(string St1)
	{

		for (int x = St1.length(); x >= 0; x--)
		{

			if (St1[x - 1] != ' ')
			{

				return St1.erase(x, St1.length() - 1);

			}

		}

	}

	void TrimRight()
	{

		_Value = TrimRight(_Value);

	}

	static string Trim(string St1)
	{

		return TrimRight(TrimLift(St1));

	}

	void Trim()
	{

		_Value = Trim(_Value);

	}

	static string ReversWordInString(string St1, string Delim = " ")
	{

		vector <string> Words = Split(St1, Delim);
		string St2;

		cout << "The string words in revers: ";

		vector <string> ::iterator iter = Words.end();
		while (iter != Words.begin())
		{

			--iter;

			St2 += *iter + " ";

		}

		return St2.substr(0, St2.length() - 1);

	}

	void ReversWordInString(string Delim = " ")
	{

		_Value = ReversWordInString(_Value, Delim);

	}

	static string ReplaceWordsInString(string St1, string WordToReplace, string Replacement)
	{

		int pos = St1.find(WordToReplace);

		while (pos != std::string::npos)
		{

			St1 = St1.replace(pos, WordToReplace.length(), Replacement);
			pos = St1.find(WordToReplace);

		}

		return St1;
	}

	void ReplaceWordsInString(string WordToReplace, string Replacement)
	{

		_Value = ReplaceWordsInString(_Value, WordToReplace, Replacement);

	}

	static string RemovePunctuations(string St1)
	{

		string St2 = "";

		for (int x = 0; x < St1.length(); x++)
		{

			if (!ispunct(St1[x]))
			{

				St2 += St1[x];

			}

		}

		return St2;

	}

	void RemovePunctuations()
	{

		_Value = RemovePunctuations(_Value);

	}

	static string JoinString(vector <string> Vstring, string delim)
	{

		string St1;

		for (int x = 0; x < Vstring.size(); x++)
		{

			St1 += Vstring[x] + (x + 1 != Vstring.size() ? delim : "");

		}

		return St1;

	}

	static string JoinString(string Arr[], int ArrLength, string delim)
	{

		string St1;

		for (int x = 0; x < ArrLength; x++)
		{

			St1 += Arr[x] + (x + 1 != ArrLength ? delim : "");

		}

		return St1;

	}

};