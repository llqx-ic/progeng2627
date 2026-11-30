#include <iostream>
#include <string>
#include <vector>

//1.fill solution grid with #
//2. scan through the grid with minimum length possible for
//given word and replace # with word at index if the word fits
//3. if word not in , add to not_found vector

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
);

void hex_fill(const std::vector<std::string>& grid
              , std::vector<std::string>& solution);

void delete_word(std::vector<std::string>& not_found, std::string word);

void search_row(const std::vector<std::string>& grid
                , const std::vector<std::string>& words
                , std::vector<std::string>& solution
                , std::vector<std::string>& not_found);

void search_col(const std::vector<std::string>& grid
                , const std::vector<std::string>& words
                , std::vector<std::string>& solution
                , std::vector<std::string>& not_found);


int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found = words;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }
}

void hex_fill(const std::vector<std::string>& grid
              , std::vector<std::string>& solution)
{
    for (int i = 0; i < grid.size(); ++i)
    {
        std::string num_hex;
        for (int j = 0; j < grid[0].size(); ++j)
        {
            num_hex += '#';
        }

        solution.push_back(num_hex);
    }
}

void delete_word(std::vector<std::string>& not_found, std::string word)
{
    for (int i = 0; i < not_found.size(); ++i)
    {
        if (not_found[i] == word)
        {
            not_found.erase(not_found.begin() + i);
        }
    }
}

void search_row(const std::vector<std::string>& grid
                , const std::vector<std::string>& words
                , std::vector<std::string>& solution
                , std::vector<std::string>& not_found)
{
    //select word to check
    for (int w_index = 0; w_index < words.size(); ++w_index)
    {
        //select row
        for (int row = 0; row < grid.size(); ++row)
        {
            //returns index of word if found in row
            std::size_t word_pos = grid[row].find(words[w_index]);
            //checking if word was found
            if (word_pos != std::string::npos)
            {
                solution[row].replace(word_pos, words[w_index].size(), words[w_index]);
                 
                //delete word from not_found
                delete_word(not_found, words[w_index]);
            }
        }
    }
}

void search_col(const std::vector<std::string>& grid
                , const std::vector<std::string>& words
                , std::vector<std::string>& solution
                , std::vector<std::string>& not_found)
{
    
    //selecting col
    for (int col = 0; col < solution[0].size(); ++col)
    {
        std::string col_word;
        for (int row = 0; row < solution.size(); ++row)
        {
            //turning col word into a string
            col_word += grid[row][col];
        }

        //selecting word to check
        for (int w_index = 0; w_index < words.size(); ++w_index)
        {
            std::size_t word_pos = col_word.find(words[w_index]);
            
            //checking if word was found
            if (word_pos != std::string::npos)
            {
                delete_word(not_found, words[w_index]);

                //adding word to solution grid
                for (int row = word_pos; 
                     row < word_pos + words[w_index].size(); ++row)
                {
                    solution[row][col] = words[w_index][row - word_pos];
                }

            }
        }
    }
}



void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
)
{
    //fill hex
    hex_fill(grid, solution);
    
    //search row
    search_row(grid, words, solution, not_found);
    
    //search column
    search_col(grid, words, solution, not_found);

}
