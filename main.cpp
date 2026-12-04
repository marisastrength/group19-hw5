#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>

using namespace std;

// constants used
const int TOTAL_DUELS = 10000;
const int AARON_ACCURACY = 3;
const int BOB_ACCURACY = 2;
const int CHARLIE_ACCURACY = 1;

// function prototypes for the duel
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);
void Aaron_shoots1(bool & B_alive, bool & C_alive);
void Bob_shoots(bool & A_alive, bool & C_alive);
void Charlie_shoots(bool & A_alive, bool & B_alive);
void Aaron_shoots2(bool & B_alive, bool & C_alive);

// function prototypes for the five unit tests
void test_at_least_two_alive();
void test_Aaron_shoots1();
void test_Bob_shoots();
void test_Charlie_shoots();
void test_Aaron_shoots2();

// aaron's first shooting strategy
void Aaron_shoots1(bool & B_alive, bool & C_alive) {
    if (C_alive == true){
        if(rand() % AARON_ACCURACY == 0){
            C_alive = false;
        }
    }
    else if (B_alive == true){
        if(rand() % AARON_ACCURACY == 0){
            B_alive = false;
        }
    }
}
// aaron's second shooting strategy
void Aaron_shoots2(bool & B_alive, bool & C_alive){
    if (B_alive == true && C_alive == true){
        return;
    }
    // shoot remaining opponent
    else{
        Aaron_shoots1(B_alive,C_alive);
    }
}

// unit test for aaron's first shooting strategy
void test_Aaron_shoots1(){
    cout<< "Unit Testing 2: Function - Aaron_shoots1()" << endl;
    bool B_alive;
    bool C_alive;

    // case 1: bob and charlie alive
    cout << "Case 1: Bob alive, Charlie alive" << endl;
    B_alive = true;
    C_alive = true;

    cout << "Aaron is shooting at Charlie" << endl;
    Aaron_shoots1(B_alive,C_alive);

    // bob should still be alive
    assert(B_alive == true);
    if(C_alive == false){
        cout << "Charlie is dead." << endl;
    }
    else{
        cout << "Aaron misses." << endl;
    }

    // case 2: bob is dead and charlie is alive
    cout << "Case 2: Bob dead, Charlie alive" << endl;
    B_alive = false;
    C_alive = true;

    cout << "Aaron is shooting at Charlie" << endl;
    Aaron_shoots1(B_alive, C_alive);

    // bob should remain dead
    assert(B_alive == false);

    if(C_alive == false){
        cout << "Charlie is dead." << endl;
    }
    else{
        cout<<"Aaron misses." << endl;
    }

    // case 3: Bob is alive and Charlie is dead
    cout << "Case 3: Bob alive, Charlie dead" << endl;
    B_alive = true;
    C_alive = false;

    cout <<"Aaron is shooting at Bob" << endl;
    Aaron_shoots1(B_alive,C_alive);

    // charlie should remain dead
    assert(C_alive == false);
    if(B_alive == false){
        cout << "Bob is dead." << endl;
    }
    else{
        cout << "Aaron misses." << endl;
    }
    cout << "All cases passed." << endl;
    cout << endl;
}


    // unit test for aaron's second shooting strategy
void test_Aaron_shoots2(){
    cout<< "Unit Testing 5: Function - Aaron_shoots2()" << endl;
    bool B_alive;
    bool C_alive;

    // case 1: bob and charlie alive
    cout << "Case 1: Bob alive, Charlie alive" << endl;
    B_alive = true;
    C_alive = true;

    cout << "Aaron intentionally misses his first shot" << endl;
    Aaron_shoots2(B_alive,C_alive);

    // both should remain alive
    assert(B_alive == true && C_alive == true);

    cout << "Both Bob and Charlie are alive." << endl;
    
    // case 2: bob is dead and charlie is alive
    cout << "Case 2: Bob dead, Charlie alive" << endl;
    B_alive = false;
    C_alive = true;

    cout << "Aaron is shooting at Charlie" << endl;
    Aaron_shoots2(B_alive, C_alive);

    // bob should remain dead
    assert(B_alive == false);

    if(C_alive == false){
        cout << "Charlie is dead." << endl;
    }
    else{
        cout<<"Aaron misses." << endl;
    }

    // case 3: Bob is alive and Charlie is dead
    cout << "Case 3: Bob alive, Charlie dead" << endl;
    B_alive = true;
    C_alive = false;

    cout <<"Aaron is shooting at Bob" << endl;
    Aaron_shoots2(B_alive,C_alive);

    // charlie should remain dead
    assert(C_alive == false);
    if(B_alive == false){
        cout << "Bob is dead." << endl;
    }
    else{
        cout << "Aaron misses." << endl;
    }
    cout << "All cases passed." << endl;
    cout << endl;

}

// main function
int main(){
    // initialize the ran num generator
    srand(time(0));

    cout << " *** Welcome to the Duel Simulator ***" << endl;
    cout << endl;

    // run all 5 unit tests
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    // variable to count wins for strategy 1
    int Aaron_wins1 = 0;
    int Bob_wins1 = 0;
    int Charlie_wins1 = 0;

    // variable to count wins for strategy 1
    int Aaron_wins2 = 0;
    int Bob_wins2 = 0;
    int Charlie_wins2 = 0;

    // begin startegy 1
    cout << "Ready to test stratrgy 1 (run 10000 times):" << endl;
    for(int i = 0; i < TOTAL_DUELS; i++){
        // all three players start alive
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;

        while(at_least_two_alive(A_alive, B_alive, C_alive)){
            if(A_alive == true){
                Aaron_shoots1(B_alive, C_alive);
            }
            if(B_alive == true && at_least_two_alive(A_alive, B_alive, C_alive)){
                Bob_shoots(A_alive,C_alive);
            }
            if(C_alive == true && at_least_two_alive(A_alive, B_alive, C_alive)){
                Charlie_shoots(A_alive, B_alive);
            }

        }
        // determine the winner
        if(A_alive == true){
            Aaron_wins1++;
        }
        else if(B_alive == true){
            Bob_wins1++;
        }
        else if(C_alive == true){
            Charlie_wins1++;
        }
    }
    // calculate winning percentages for strategy 1
    double Aaron_percent1 = Aaron_wins1 * 100.0 / TOTAL_DUELS;
    double Bob_percent1 = Bob_wins1 * 100.0 / TOTAL_DUELS;
    double Charlie_percent1 = Charlie_wins1 * 100.0 / TOTAL_DUELS;

    // display results for strategy 1
    cout << "Aaron won " << Aaron_wins1 << "/" << TOTAL_DUELS << " duels or " << Aaron_percent1 << "%" << endl;
    cout << "Bob won " << Bob_wins1 << "/" << TOTAL_DUELS << " duels or " << Bob_percent1 << "%" << endl;
    cout << "Charlie won " << Charlie_wins1 << "/" << TOTAL_DUELS << " duels or " << Charlie_percent1 << "%" << endl;
    cout << endl;

    // begin startegy 2
    cout << "Ready to test strategy 2 (run 10000 times):" << endl;
    for(int i = 0; i < TOTAL_DUELS; i++){
        // all three players start alive
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;

        while(at_least_two_alive(A_alive, B_alive, C_alive)){
            if(A_alive == true){
                Aaron_shoots2(B_alive, C_alive);
            }
            if(B_alive == true && at_least_two_alive(A_alive, B_alive, C_alive)){
                Bob_shoots(A_alive,C_alive);
            }
            if(C_alive == true && at_least_two_alive(A_alive, B_alive, C_alive)){
                Charlie_shoots(A_alive, B_alive);
            }

        }
        // determine the winner
        if(A_alive == true){
            Aaron_wins2++;
        }
        else if(B_alive == true){
            Bob_wins2++;
        }
        else if(C_alive == true){
            Charlie_wins2++;
        }
    }
    // calculate winning percentages for strategy 1
    double Aaron_percent2 = Aaron_wins2 * 100.0 / TOTAL_DUELS;
    double Bob_percent2 = Bob_wins2 * 100.0 / TOTAL_DUELS;
    double Charlie_percent2 = Charlie_wins2 * 100.0 / TOTAL_DUELS;

    // display results for strategy 1
    cout << "Aaron won " << Aaron_wins2 << "/" << TOTAL_DUELS << " duels or " << Aaron_percent2 << "%" << endl;
    cout << "Bob won " << Bob_wins2 << "/" << TOTAL_DUELS << " duels or " << Bob_percent2 << "%" << endl;
    cout << "Charlie won " << Charlie_wins2 << "/" << TOTAL_DUELS << " duels or " << Charlie_percent2 << "%" << endl;
    cout << endl;

    // compare percentages to determine which strategy is better
    if(Aaron_percent2 > Aaron_percent1){
        cout << "Strategy 2 is better than strategy 1." << endl;
    }
    else if(Aaron_percent1 > Aaron_percent2){
        cout << "Strategy 1 is better than strategy 2." << endl;
    }
    else{
        cout << "Both strategies are equally effective." << endl;
    }
    return 0;
}
    

