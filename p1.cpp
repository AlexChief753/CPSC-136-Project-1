/************************************************************/
/* Author:         Alexander Lowe                           */
/* Major:          Computer Science                         */
/* Creation Date:  January 31, 2024                         */
/* Due Date:       February 2, 2024                         */
/* Course:         CSC136 030                               */
/* Professor Name: Dr. Spiegel                              */
/* Assignment:     #1                                       */
/* Filename:       p1.cpp                                   */
/* Purpose:        This program will read data representing */
/*                 playing cards and process the data such  */
/*                 that it can be output in a detailed      */
/*                 report with information about the cards. */
/*                                                          */
/************************************************************/

// Include Statements
#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
using namespace std;

// Enumerations
enum Rank {Ace,Two,Three,Four,Five,Six,Seven,Eight,Nine,Ten,Jack,Queen,King};
enum Suit {Clubs,Diamonds,Spades,Hearts};

// Struct
struct Card
{ Rank rank;
  Suit suit;
};

// Function Prototypes
void readIn(ifstream &inf, Card theHand[], int &totalCards);
void processCardRanks(Card theHand[], int totalCards, int rank[]);
void processCardSuits(Card theHand[], int totalCards, int suit[]);
Rank getRank(int cardValue);
Suit getSuit(int cardValue);
void printHand(Card theHand[], int totalCards);
void printCard(Card theCard);
Card int2Card(int value);
void rankReport(int rank[]);
void suitReport(int suit[]);
ostream &operator<<(ostream &out, const Rank &theRank);
ostream &operator<<(ostream &out, const Suit &theSuit);
bool openFile(ifstream &inf);

// Main
int main()
// Declare Variables
{ Card theHand[52];
  int totalCards=0;
  int rank[13]={0}; 
  int suit[4]={0};
  ifstream file;
  // If file is not found, terminate program
  if(!openFile(file)){
    cout << "File not found.\n";
    abort();
}
  else{
    cout<< "File opened successfully.\n\n";
}
  readIn(file, theHand, totalCards);
  processCardRanks(theHand, totalCards, rank);
  processCardSuits(theHand, totalCards, suit);
  printHand(theHand, totalCards);
  suitReport(suit);
  rankReport(rank);
  // COMPLETE main()
}

//Function: openFile()	
// Description: The function "openfile()" prompts the user for input 
// and attempts to open a file with a name equal to input that the
// user provides. Returns true if file found and opened and false if not.
// References and updates the ifstream variable.
// Parameters: ifstream file - IMPORT/EXPORT - file
// Return Value: Boolean
// WRITE openFile() HERE
bool openFile(ifstream &inf)
{ string fileName;
  cout << "Enter File Name: ";
  cin >> fileName;
  inf.open(fileName.c_str());
  return(!inf.fail());  
}

// Function: readIn()
// Description: The function "readIn()" gets passed the file that was opened 
//  and an array of Card struct named "theHand".
//  Using a while loop, the file is read into the variable theHand, one card at 
//  a time, while keeping count of the total cards input.
// Parameters: ifstream inf - IMPORT 		- file
//             Card theHand[] - EXPORT 		- array of Card object
//             int totalCards - IMPORT/EXPORT    - # number of cards
// Return Value: NONE
void readIn(ifstream &inf, Card theHand[], int &totalCards)
{ int value;
  while( inf >> value)
    theHand[totalCards++]=int2Card(value);
}

// Function: processCardRanks()
// Description: processCardRanks() finds out how many cards belong to each rank.
// Parameters: Card theHand[] - IMPORT 	- card int value
//             int totalCards - IMPORT 	- # number of cards
//             int rankCounts - EXPORT	- # of ranks
// Return Value: NONE
void processCardRanks(Card theHand[], int totalCards, int rankCounts[])
 {  int i;
    for(i=0; i< totalCards; i++){
        rankCounts[theHand[i].rank]++;
   }
 }

// Function: processCardSuits(), complete with documentation, is to be written here
// Function: processCardSuits()
// Description: processCardSuits() finds out how many cards belong to each suit.
// Parameters: Card theHand[] - IMPORT 	- card int value
//             int totalCards - IMPORT 	- # number of cards
//             int suitCounts - EXPORT	- # of suits
// Return Value: NONE
void processCardSuits(Card theHand[], int totalCards, int suitCounts[]){
    int i;
    for(i=0; i< totalCards; i++){
        suitCounts[theHand[i].suit]++;
    }
}

// Function: getRank()
// Description: getRank() finds out what rank a card belongs to
// Parameters: int cardValue - IMPORT - card int value
// Return Value: struct
// Function: getRank() is to be written here
 Rank getRank(int cardValue)
 { return((Rank)(cardValue % 13));
 }


// Function: getSuit()
// Description: getSuit() finds out what suit a card belongs to
// Parameters: int cardValue - IMPORT - card int value
// Return Value: struct
 Suit getSuit(int cardValue)
 { return((Suit)(cardValue / 13));
 }

// Function: printCard()
// Decription:  The function "printCard()" gets passed "theCard" struct and outputs the card.
// Parameters: Card theCard - IMPORT - card rank, card suit
// Return Value: NONE
void printCard(Card theCard)
{ cout << theCard.rank << theCard.suit << " ";
}

// Function: printHand() is to be written here
// Description:  The function "printHand()" gets passed 
//Parameters: Card thehand[] - IMPORT - card int value
//            int totalCards - IMPORT - total # of cards
// Return Value: NONE
void printHand(Card theHand[], int totalCards){
  cout << "Cards in hand:\n";
  int i;
  for (i = 0; i < totalCards; i++){
    cout << theHand[i].rank << " ";
    cout << theHand[i].suit << "\n";
  }
  cout << "\n";
}

// Function: int2Card()
// Description: int2Card finds the cards rank and suit by utilizing getRank()
//  and getSuit() and then returns a Card struct.
// Parameters: int value - IMPORT - card #
// Return Value: struct
Card int2Card(int value)
{ Card theCard;
  theCard.rank = getRank(value);
  theCard.suit= getSuit(value);
  return theCard;
}  

// Function: rankReport()
// Description: rankReport() outputs the ranks that had one or more entries 
//  within the hand and the rank or ranks with the greatest number of cards.
// Parameters: int rank[] - IMPORT - # of cards in each rank
// Return Value: NONE
void rankReport(int rank[])
{ const string rankString[13]={"Ace","Two","Three","Four","Five","Six",
			  "Seven","Eight","Nine","Ten","Jack","Queen","King"};
  int max = 0;		// Tracks the largest number of cards in any rank
  bool multi;    // Used to record if two or more ranks have max cards
  cout << "\nRank report:\nCards that had one or more entries in their ranks:" << endl;
  int i;
  for (i=0; i<13; i++){
    if(rank[i] > 0){
      cout << rankString[i] << ": " << rank[i] << "\n";
    }
    if (rank[i] > max){
      max = rank[i];
    }
  }
  cout<<"Rank(s) with the most cards:\n";
  int j;
  for (j=0; j<13; j++){
    if(rank[j] == max){
      cout<<rankString[j]<<"\n";
    }
  }
}

// Function: suitReport()
// Description: suitReport() outputs the number of cards belonging to each suit
// in the hand, and then outputs whether the hand was a flush or not based on
// the quantity of cards belonging to each suit in the hand.
// Parameters: int suit[] - IMPORT - # of cards in each suit
// Return Value: NONE
void suitReport(int suit[])
{ const string suitString[]={"Clubs", "Diamonds", "Spades", "Hearts"};
  string suitName;
  int suitsRepresented;// Used to count how many different suits in Card array
  // ADD CODE HERE
  cout << "Suit report:\n";
  int i;
  for(i=0; i<4; i++){
    cout << suitString[i] << ": " << suit[i]<< "\n";
    if(suit[i] > 0){
      suitsRepresented++;
    };
  }
  if(suitsRepresented>1){
    cout<<"The hand was not a flush.\n";
  }
  else{
    cout<<"The hand was a flush!\n";
  }
}

// Function: operator <<(ostream &out, const Rank theRank)
// Description: Overloaded << operator that prints a Rank
// Parameters: Rank theRank - IMPORT - A card rank
// Return Value: The stream
ostream &operator<<(ostream &out, const Rank &theRank)
{ const char ranks[]={'A','2','3','4','5','6','7','8','9','T','J','Q','K'};
  out << ranks[theRank];
  return(out);
}  

// Function: operator <<(ostream &out, const Suit &theSuit)
// Description: Overloaded << operator that prints a Suit
// Parameters: Suit theSuit - IMPORT - A card suit
// Return Value: The stream
ostream &operator<<(ostream &out, const Suit &theSuit)
{ const char suits[]={'C','D','S','H'};
  out << suits[theSuit];
  return(out);
} 

