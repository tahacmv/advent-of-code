#include<fstream>
#include<iostream>
#include<string>
#include<set>
#include<map>
#include<algorithm>
#include<vector>
using namespace std;
int main(){
	std::set<int> nums;
	std::map<const int*, std::size_t> m;	
	std::ifstream infile("input.txt");
	string myText;
	while(getline(infile, myText)){
		int n = std::stoi(myText);
		auto [it, inserted] = nums.insert(n);
		++m[&(*it)];
	}
	std::vector<std::pair<const int*, std::size_t>> ranking(m.begin(), m.end());

	std::sort(ranking.begin(), ranking.end(), [](const auto& left, const auto& right){
		return left.second > right.second;
	});

	long long result = 1;
	long long result_min = 1;
	std::cout << "3 most frequent IDs: " << std::endl;
	for(std::size_t i = 0; i < std::min<std::size_t>(3, ranking.size()); ++i){
		std::cout << "Most occuring Element[" << i << "] : " << *ranking[i].first << ", Occurences: " << ranking[i].second << std::endl;
		result *= *ranking[i].first;

		std::cout << "Least occuring Element[" << ranking.size() - 1 - i << "] : " << *ranking[ranking.size() - 1 - i].first << ", Occurences: " << ranking[ranking.size() - 1 - i].second << std::endl;
		result_min *= *ranking[ranking.size() - 1 - i].first;
	}

	std::cout << "Product of 3 most common elements: " << result << std::endl;

	std::cout << "Product of 3 least common elements" << result_min << std::endl;
	
	return 0;
}
