#include <stdio.h>
#include <stdlib.h>

int getTotalScore(FILE* input){
    char line[8];
    int totalScore = 0;

    while (fgets(line, sizeof(line), input) != NULL)
    {
        int roundScore = 0;

        char opponent = line[0];
        char me = line[2];

        // Shape points for Player 2 (X, Y, Z)
        if (me == 'X')
        {
            roundScore += 1;
        }
        else if (me == 'Y')
        {
            roundScore += 2;
        }
        else if (me == 'Z')
        {
            roundScore += 3;
        }
       if ((opponent == 'A' && me == 'X') ||
            (opponent == 'B' && me == 'Y') ||
            (opponent == 'C' && me == 'Z'))
        {
            roundScore += 3;
        }
        else if ((opponent == 'C' && me == 'X') ||
                 (opponent == 'A' && me == 'Y') ||
                 (opponent == 'B' && me == 'Z'))
        {
            roundScore += 6;
        }

        totalScore += roundScore;
    }
    return totalScore;
}

int getAnswerForPartII(FILE* input){
    int totalScore = 0;

    char line[8];

    while(fgets(line, sizeof(line), input) != NULL){
        char opponent = line[0];
        char me = line[2];
        int roundScore = 0;
        
        // i need to loose
        if(me == 'X'){
            roundScore += 0;
            if(opponent == 'A'){
                roundScore += 3;
            }else if(opponent == 'B'){
                roundScore += 1;
            }else if(opponent == 'C'){
                roundScore += 2;
            }
        }else if(me == 'Y'){ // draw
            roundScore += 3;
            if(opponent == 'A'){
                roundScore += 1;
            }else if(opponent == 'B'){
                roundScore += 2;
            }else if(opponent == 'C'){
                roundScore += 3;
            }
        }else if(me == 'Z'){ // i need to win   
            roundScore += 6;
            if(opponent == 'A'){
                roundScore += 2;
            }else if(opponent == 'B'){
                roundScore += 3;
            }else if(opponent == 'C'){
                roundScore += 1;
            }
        }

        totalScore += roundScore;
    }
    return totalScore;
}

int main()
{
    /*
        Player 1 (opponent): A(Rock), B(Paper), C(Scissors)
        Player 2 (me):       X(Rock), Y(Paper), Z(Scissors)

        1 - Rock
        2 - Paper
        3 - Scissors
        3 - If the round is draw
        6 - Won

        Rock beats Scissors
        Scissors beats Paper
        Paper beats Rock
    */

    const char *filename = "inputs.txt";

    FILE *inputFile = fopen(filename, "r");
    if (inputFile == NULL)
    {
        printf("Error - unable to open the file\n");
        exit(EXIT_FAILURE);
    }

    printf("Part 1: %d\n", getTotalScore(inputFile));
    rewind(inputFile);
    printf("Part 2: %d", getAnswerForPartII(inputFile));

    fclose(inputFile);
    return 0;
}
