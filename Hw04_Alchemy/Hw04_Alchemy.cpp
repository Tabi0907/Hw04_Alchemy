#include <iostream>
#include <vector>
#include <string>

// [PotionRecipe 클래스]
class PotionRecipe {
public:
    // 멤버 변수
    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName_(name), ingredients_(ingredients) {
    }

    // 검색 실패 시 반환
    PotionRecipe() : potionName_("NONE") {}

    // Getter 함수
    const std::string& GetPotionName() const { return potionName_; }
    const std::vector<std::string>& GetIngredients() const { return ingredients_; }

private:
    std::string potionName_;
    std::vector<std::string> ingredients_; // 다중 재료
};

// [AlchemyWorkshop 클래스]
class AlchemyWorkshop {
public:
    // 초기 공병 10개
    AlchemyWorkshop() : emptyBottles_(10) {}

    // 레시피 추가
    void AddRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
        recipes_.push_back(PotionRecipe(name, ingredients));
        std::cout << ">> 레시피 '" << name << "' 추가 완료." << std::endl;
    }

    // 모든 레시피 출력 (range-for)
    void DisplayAllRecipes() const {
        if (recipes_.empty()) {
            std::cout << "등록된 레시피가 없습니다." << std::endl;
            return;
        }
        std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
        for (const auto& r : recipes_) {
            std::cout << "- " << r.GetPotionName() << " | 재료: ";
            for (size_t i = 0; i < r.GetIngredients().size(); ++i) {
                std::cout << r.GetIngredients()[i] << (i < r.GetIngredients().size() - 1 ? ", " : "");
            }
            std::cout << std::endl;
        }
        std::cout << "현재 보유 공병: " << emptyBottles_ << "개" << std::endl;
    }

    // 이름으로 검색 (range-for)
    PotionRecipe SearchRecipeByName(const std::string& name) const {
        for (const auto& r : recipes_) {
            if (r.GetPotionName() == name) {
                return r;
            }
        }
        return PotionRecipe(); // 검색 실패 시 "NONE" 
    }

    // 특정 재료를 사용하는 모든 레시피 검색
    std::vector<PotionRecipe> SearchRecipeByIngredient(const std::string& ingredient) const {
        std::vector<PotionRecipe> results;
        for (const auto& r : recipes_) {
            for (const auto& ing : r.GetIngredients()) {
                if (ing == ingredient) {
                    results.push_back(r);
                    break;
                }
            }
        }
        return results;
    }

    // 3단계 기능: 물약 제조(지급) 및 공병 반환
    void CraftAndGivePotion(const std::string& name) {
        PotionRecipe r = SearchRecipeByName(name);
        if (r.GetPotionName() == "NONE") {
            std::cout << ">> 해당 레시피가 없습니다." << std::endl;
            return;
        }

        if (emptyBottles_ > 0) {
            emptyBottles_--;
            std::cout << ">> '" << name << "' 제조 완료! (남은 공병: " << emptyBottles_ << ")" << std::endl;
        }
        else {
            std::cout << ">> 공병이 부족합니다!" << std::endl;
        }
    }

    void ReturnEmptyBottle() {
        emptyBottles_++;
        std::cout << ">> 공병 반환 완료. (현재 공병: " << emptyBottles_ << ")" << std::endl;
    }

private:
    std::vector<PotionRecipe> recipes_;
    int emptyBottles_;
};

// [Main 함수]
int main() {
    AlchemyWorkshop workshop;

    while (true) {
        std::cout << "\n1.추가 2.목록 3.이름검색 4.재료검색 5.제조 6.반환 7.종료\n선택: ";
        int choice;
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            std::string name;
            std::cout << "이름: "; std::cin.ignore(); std::getline(std::cin, name);
            std::vector<std::string> ings;
            std::string temp;
            std::cout << "재료(끝 입력): \n";
            while (std::getline(std::cin, temp) && temp != "끝") ings.push_back(temp);
            workshop.AddRecipe(name, ings);
        }
        else if (choice == 2) {
            workshop.DisplayAllRecipes();
        }
        else if (choice == 3) {
            std::string name;
            std::cout << "검색명: "; std::cin.ignore(); std::getline(std::cin, name);
            PotionRecipe r = workshop.SearchRecipeByName(name);
            std::cout << "결과: " << r.GetPotionName() << std::endl;
        }
        else if (choice == 4) {
            std::string ing;
            std::cout << "재료명: "; std::cin.ignore(); std::getline(std::cin, ing);
            std::vector<PotionRecipe> res = workshop.SearchRecipeByIngredient(ing);
            std::cout << "검색된 수: " << res.size() << std::endl;
        }
        else if (choice == 5) {
            std::string name;
            std::cout << "제조할 이름: "; std::cin.ignore(); std::getline(std::cin, name);
            workshop.CraftAndGivePotion(name);
        }
        else if (choice == 6) {
            workshop.ReturnEmptyBottle();
        }
        else if (choice == 7) break;
    }
    return 0;
}