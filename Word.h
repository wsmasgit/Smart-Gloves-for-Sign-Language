#include <string>
using namespace std; 

class Word{

  private:
    int thumb; 
    int index;
    int middle; 
    int ring;
    int pinky; 
    string word; 

  public: 
    // setter
    // getter


// takes the voltage values of each flex sensor and saves it to a csv with the subsequent word at the end 
void setWord(int thumbValue, int indexValue, int middleValue, int ringValue, int pinkyValue, string w){ 
  thumb  = thumbValue;
  index  = indexValue;
  middle = middleValue;
  ring   = ringValue;
  pinky  = pinkyValue;
  word   = w;
}

// returns a word based on felx sensor voltage value and prints it in the console 
string getWord(){
  return word;
}

void trainingMode(){
  //call on setWord() and use scanner
  // scanner so i can input the readings as a subsequent word
}

};

int main(){

  return 0; 
}
