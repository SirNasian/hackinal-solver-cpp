#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Word
{
	std::string value;
	int similarity;
};

std::vector<Word> readWords(const char *match, const int &similarity)
{
	std::vector<Word> words;
	std::string line;
	std::ifstream file("words", std::ios::in);

	while (std::getline(file, line))
	{
		int line_similarity = 0;

		for (int i = 0; i < line.length(); i++)
			if (line[i] == match[i])
				line_similarity++;

		if (line_similarity == similarity)
			words.push_back({ line, similarity });
	}

	file.close();
	return words;
}

void writeWords(std::vector<Word> &words)
{
	std::ofstream file("words", std::ios::trunc);
	for (int i = 0; i < words.size(); i++)
		file << words[i].value << std::endl;
}

int main(int argc, char **argv)
{
	if (argc < 3)
		return 1;

	const char *match = *(argv+1);
	const int similarity = std::stoi(*(argv+2));

	std::vector<Word> words = readWords(match, similarity);
	for (int i = 0; i < words.size(); i++)
		std::cout << words[i].value << std::endl;

	writeWords(words);
	return 0;
}
