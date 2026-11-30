#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
#include <stdexcept>
using namespace std;

// 추가 2 : 문자열 전체를 소문자로 바꾸는 함수 (A와 a를 같은 단어로 보기 위함)
string toLower(string text) {
    for (char& c : text) {
        if (c >= 'A' && c <= 'Z')
            c = c - 'A' + 'a';
    }
    return text;
}

vector<string> tokenize(string text) {
    vector<string> words;
    string word = "";

    for (char c : text) {
        if (c == ' ' || c == '\n' || c == '\t') {
            if (word != "") {
                words.push_back(word);
                word = "";
            }
        }
        else {
            word += c;
        }
    }

    if (word != "")
        words.push_back(word);

    return words;
}

class Document {
public:
    string filename;
    vector<string> words;
    vector<double> tfVector;
    double similarity;

    Document(string filename) {
        this->filename = filename;
        similarity = 0.0;
    }

    void load() {
        ifstream file(filename);

        if (!file)
            throw runtime_error("파일을 열 수 없습니다: " + filename);

        string text = "";
        string line;

        while (getline(file, line))
            text += line + " ";

        words = tokenize(text);
        file.close();
    }
};

int findWord(const vector<string>& vocabulary, string word) {
    for (int i = 0; i < vocabulary.size(); i++) {
        if (vocabulary[i] == word)
            return i;
    }
    return -1;
}

vector<string> buildVocabulary(const vector<Document>& documents) {
    vector<string> vocabulary;

    for (const Document& doc : documents) {
        for (string word : doc.words) {
            if (findWord(vocabulary, word) == -1)
                vocabulary.push_back(word);
        }
    }

    return vocabulary;
}

vector<double> makeTFVector(const vector<string>& words, const vector<string>& vocabulary) {
    vector<double> tf(vocabulary.size(), 0.0);

    for (string word : words) {
        int index = findWord(vocabulary, word);
        if (index != -1)
            tf[index]++;
    }
    return tf;
}

// 추가 1 : 각 단어가 몇 개의 문서에 나왔는지 세서 IDF = log10(총 문서 수 / 단어가 나온 문서 수) 계산
vector<double> makeIDF(const vector<Document>& documents, const vector<string>& vocabulary) {
    vector<double> idf(vocabulary.size(), 0.0);

    for (int i = 0; i < vocabulary.size(); i++) {
        int docCount = 0;
        for (const Document& doc : documents) {
            if (findWord(doc.words, vocabulary[i]) != -1)
                docCount++;
        }
        idf[i] = log10((double)documents.size() / docCount);
    }
    return idf;
}

// 추가 1 : 선택한 표현 방식에 따라 벡터를 만드는 함수
// mode 1 : Count Vector     - 단어가 나온 횟수 그대로 (기존 TF Vector)
// mode 2 : Binary Vector    - 단어가 있으면 1, 없으면 0
// mode 3 : Smoothing TF     - 횟수 / 문서 내 총 단어 수 (그냥 빈도는 너무 커지므로 문서 길이로 나눔)
// mode 4 : TF-IDF Vector    - (횟수 / 전체 단어 수) * IDF
vector<double> makeVector(const vector<string>& words, const vector<string>& vocabulary,
                          const vector<double>& idf, int mode) {
    vector<double> v = makeTFVector(words, vocabulary);   // 먼저 단어 횟수를 센다

    for (int i = 0; i < v.size(); i++) {
        if (v[i] == 0)
            continue;   // 없는 단어는 모든 방식에서 0

        if (mode == 2)
            v[i] = 1;
        else if (mode == 3)
            v[i] = v[i] / words.size();
        else if (mode == 4)
            v[i] = (v[i] / words.size()) * idf[i];
    }
    return v;
}

// 사용자에게 min ~ max 사이의 번호를 입력받는 함수 (잘못 입력하면 예외를 던짐)
int askChoice(string message, int min, int max) {
    cout << message;
    string input;
    getline(cin, input);

    if (input.size() != 1 || input[0] < '0' + min || input[0] > '0' + max)
        throw invalid_argument("잘못된 번호입니다: " + input);

    return input[0] - '0';
}

double cosineSimilarity(const vector<double>& a, const vector<double>& b) {
    double dot = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for (int i = 0; i < a.size(); i++) {
        dot += a[i] * b[i];
        normA += a[i] * a[i];
        normB += b[i] * b[i];
    }

    if (normA == 0 || normB == 0)
        return 0.0;

    return dot / (sqrt(normA) * sqrt(normB));
}

void printVector(const vector<double>& v) {
    cout << "[ ";

    for (double value : v)
        cout << value << " ";

    cout << "]" << endl;
}

int main() {
    try {
        vector<Document> documents;

        documents.push_back(Document("doc1.txt"));
        documents.push_back(Document("doc2.txt"));
        documents.push_back(Document("doc3.txt"));
        documents.push_back(Document("doc4.txt"));

        for (Document& doc : documents)
            doc.load();

        // 추가 2 : 전처리 방식 선택
        int preprocess = askChoice("전처리 방식을 선택하세요 (1: 원문 그대로, 2: 소문자화): ", 1, 2);
        // 추가 1 : 벡터 표현 방식 선택
        int mode = askChoice("벡터 표현 방식을 선택하세요 (1: Count, 2: Binary, 3: Smoothing TF, 4: TF-IDF): ", 1, 4);

        if (preprocess == 2) {
            for (Document& doc : documents) {
                for (string& word : doc.words)
                    word = toLower(word);
            }
        }

        vector<string> vocabulary = buildVocabulary(documents);
        vector<double> idf = makeIDF(documents, vocabulary);

        cout << "Vocabulary" << endl;
        cout << "[ ";

        for (string word : vocabulary)
            cout << word << " ";
        cout << "]" << endl;

        for (Document& doc : documents)
            doc.tfVector = makeVector(doc.words, vocabulary, idf, mode);

        cout << endl;
        cout << "Document TF Vectors" << endl;

        for (Document& doc : documents) {
            cout << doc.filename << " ";
            printVector(doc.tfVector);
        }

        cout << endl;
        cout << "검색어를 입력하세요: ";

        string query;
        getline(cin, query);

        // 질의도 문서와 같은 전처리, 같은 표현 방식으로 벡터를 만든다
        if (preprocess == 2)
            query = toLower(query);

        vector<string> queryWords = tokenize(query);

        vector<double> queryVector = makeVector(queryWords, vocabulary, idf, mode);

        cout << "Query TF Vector ";
        printVector(queryVector);

        cout << endl;
        cout << "Search Result" << endl;

        for (Document& doc : documents) {
            doc.similarity = cosineSimilarity(queryVector, doc.tfVector);

            cout << doc.filename << " : " << doc.similarity << endl;
        }

        int bestIndex = 0;

        for (int i = 1; i < documents.size(); i++) {
            if (documents[i].similarity >
                documents[bestIndex].similarity)
                bestIndex = i;
        }

        cout << endl;
        cout << "가장 유사한 문서: " << documents[bestIndex].filename << endl;
        cout << "유사도: " << documents[bestIndex].similarity << endl;
    }
    catch (const exception& e) {
        cerr << "오류: " << e.what() << endl;
        return 1;
    }

    return 0;
}