#include <stdio.h>	//standard input output library
#include <stdlib.h>	//this is the source of the rand,strand
#include <time.h>	//for time (NULL) to seed rand generator
#include <string.h>	//for strings



//PLEASE USE CTRL + F TO FIND OTHER SECTION OF CODE

//COMMENT LEGEND:
//KEY ASPECTS: Important technical side, rules of which are being followed also exalingsoem code piecces
//PLAIN ENGLISH: Used to exaplain what the code does if you were to speak to domeone who didnt know the code

//NEW CODE AND CONCEPTS UTILIZED TO GET THIS PROJECT WORKING:

//CODE:
// - strcmp - compares two strings, It returns 0 when the strings are EXACTLY equal, Example: if your hand has an ace ("A") the rank is "A", return 11 makes more sense in Section 1
// - goto - for flow control, it's used correctly for “jump to settlement” after a bust
// - static - means variable exists throughtout the entire lifetime of program, not "destoryed" when function returns
// 
//CONCEPTS:
// - parallel arrays - two arrays (deckRanks[], deckSuits[]) that track the same card but store different information. Example: deckRanks[i] holds "A", deckSuits[i] holds 'S' for Ace of Spades. *THIS WAS MOST INTERSTING
// - pointer-to-string literals — the deck doesn't store copies of strings, it stores pointers to constant text like "A", "10", "K".
// - pointer-to-top - was used to keep track to top of cards makes more sense in section 6 
// - soft total - happens when an ace was used and didnt bust (>21, ex Ace + 6 = 11) of which the dealer must hit again used in section 8 
// - goto - a way to jump to a different section of the program to perfom an action of whcih doesnt need to return anything of which it also allows to to contiune the code very natually
// - automatic reshuffling for certain criteria - was a special shuffling thats utilized when more than 40 cards were used in a round this is accurate to real blackjack as they would reshuffle once more than 75% of the deck is used to keep the deck fresh

//IMPORTANCE OF THIS SECTION:
// - For myself to lay out everyaspect to both the team but also professor
// - Also to go back and forth between blackjack and C++ logic 





//SECTION 1 -------- Card rank/value helpers (rank is a string like "2".."10","J","Q","K","A")  
int card_value(const char* r)
{
	if (strcmp(r, "A") == 0) //Just saying if i get a "A" it retuns a value of 11 BUT the == 0 is necessary as it like saying if 
		return 11;

	if (strcmp(r, "K") == 0 || strcmp(r, "Q") == 0 || strcmp(r, "J") == 0 || strcmp(r, "10") == 0)
		return 10;
	/* single-digit ranks "2".."9" */
	return r[0] - '0';// this line b saying whatever you get back it maintast that value ie sting is 3, r[0] = 3, so result is 3 the r[0] is jsu tsayign whatever value i get take that first value and dislay it 
}
//KEY ASPECTS:
// - the r is a pointer to a string literal>>>string literals are 2,3,4,...10,Q,J,K as they are stored in read only mode
// - strcmp compares two strings, It returns 0 when the strings are EXACTLY equal, So this means: if the rank is "A", return 11
// - When the card rank is "10", the variable r points to the string literal "10", and strcmp(r,"10") compares the characters in that string to see if they match.

//PLAIN ENGLISH: 
// - Just saying if i get a "A" it retuns a value of 11 BUT the == 0 is necessary as it like saying if (a==b) do this thing its necesary for this command
// - Sectins purpose was to give values to the "face"/cards that dont have a visual value ie K doesnt say 10 but means 10 





//SECTION 2 -------- Recompute best blackjack value: count aces as 11, then drop to 1 while >21 
int hand_value(const char* handRanks[], int count)
{
	int total = 0, aces = 0;//running sum of all card values in hand and count of aces currently treated as 11

	for (int i = 0; i < count; i++)//loops each card in hand
	{
		total += card_value(handRanks[i]); //simple adding the va;ues for each card using card_value --- Also note calling function card_value see section 1 --- handRanks is a pass by reference in main of pRanks 

		if (strcmp(handRanks[i], "A") == 0) //this being used to track it 
			aces++;
	}

	//ACE LOGIC: 
	// - As aces can have two values both 11 and 1 depending upon scenario
	// - If we bust that beiing>21 AND we have aces counte as 11 then reduce ace from 11->1 otherwise return
	// - Repeat until either total is <= 21 or no aces left

	while (total > 21 && aces > 0)
	{
		total -= 10; //this chages the total reducing that 11 - 10 to give us the 1 to utilize the aces alteranative nmbers ex: First card is 5, then ace (11) current total is 16, hit gets a num to make hand >21 ie 6 while commences as he ar now true so ace is now 1  
		aces--;//marking that we needed to change it  
	}

	return total;//final hand value kinda a given
}
// KEY ASPECTS:
// - handRanks[] is an array of pointers to string literals ("2","3",...,"A")
// - Each Ace is initially counted as 11; if total > 21, reduce Ace(s) to 1
// - card_value() is reused to convert each rank to its numeric blackjack value
// - strcmp(...) is used to identify Aces

// PLAIN ENGLISH:
// - Adds up the total value of all cards in a hand
// - Adjusts Aces from 11 -> 1 if necessary to avoid busting (>21)
// - Returns the best possible hand value according to blackjack rules





//SECTION 3 -------- Detect if total is soft (at least one Ace still counted as 11) 
int is_soft_total(const char* handRanks[], int count)
{
	int total = 0, aces = 0;//running sum of all card values in hand and count of aces

	for (int i = 0; i < count; i++) //just counts cards this section same from last
	{
		if (strcmp(handRanks[i], "A") == 0) //same check code piece section 1 ie is an ace
		{
			total += 11; //count ace as 11 initally
			aces++;		 //track that we have an ace that could be rdeuced later
		}

		else
			total += card_value(handRanks[i]);//all other cards use normal blackjack valeues and rules>>>we did this in last section just adding hand
	}

	//Ace Adjustment: If total >21 convert ace from 11->1
	while (total > 21 && aces > 0)
	{
		total -= 10;
		aces--;
	}

	//Returns true (1) hit if 17 which is soft or false (0)->hard->stand if 17  
	// - Atleast one Ace is still counted as 11(Soft hand)
	// - Total is 21 or less
	return aces > 0 && total <= 21;
}
// KEY ASPECTS:
// - handRanks[] is an array of pointers to string literals ("2","3",...,"A")
// - Each Ace is initially counted as 11; if total > 21, reduce Ace(s) to 1
// - card_value() converts card ranks to numeric blackjack values
// - strcmp(...) is used to identify Aces
// - Returns 1 (true) if the hand is “soft” — meaning at least one Ace is still counted as 11

// PLAIN ENGLISH:
// - Adds up the total value of a hand, treating Aces as flexible (11 or 1)
// - Checks if the hand is “soft,” meaning an Ace is still valued at 11
// - This is important for dealer rules: dealer hits on soft 17 (Ace + 6)
// - SOFT = when hitting multiple times in order to achieve that number ie hit 3 times to get 17 VS HARD = Outright given 17 ie both cards intially added up to 17 (Ace (of 11) + 6 = 17)
// - This part is stricly for the dealer --- In the rules of blackjack deaker must stand on a 17 if an ace is counted as an 11 ie Ace + 6 - called soft due to flexiabiluty 





//SECTION 4 -------- Deck (52 cards) using parallel arrays: rank labels (constchar*) + suit chars 
void init_deck(const char* deckRanks[52], char deckSuits[52])
{
	static const char* ranks13[13] = { "2","3","4","5","6","7","8","9","10","J","Q","K","A" };//putting all the card values into the string based array for simplicity 
	static const char suits4[4] = { 'C','D','H','S' }; // clubs, diamonds, hearts, spades --- having a string base array with the houses 
	int k = 0;

	for (int s = 0; s < 4; s++)//looping the houses 
	{
		for (int r = 0; r < 13; r++)//loops individual value
		{
			deckRanks[k] = ranks13[r]; //assigbing a pointer to real number stirng literal 
			deckSuits[k] = suits4[s];  //assigng a house character
			k++;					   //move onto next card both num and house 
		}
	}
}
//KEY ASPECTS:
// - deckRanks[52] and deckSuits[52] NOTE ar 4 suits of 13 ranks = 52 so 2Hearts, 2Diamonds, 2Clubs, 2Spades 
// - Thes are parallel array meaning they are the same size used to stored data of which becuase they are the same size they share the same index ie first four elemnts will be Ace,Diamond,Heart<Clubs otehr array is 2,2,2,2 kidna neat
// - ranks13[] sptre sting literals for "2"..."A": suits4[] sotres suit charactes
// - static means these arrays exist for the entier progrm lifetime>>isnt destoyed when ending funciton safely retun pointer to it
// - const char* means we are pointing to sting literlals that cannot be changed 
// - Two nested loops create every possible combination of both ranks and suits = 52 cards
// - deckRanks[k] and deckSuits[k] store pointers/values; no copying or strings occurs

//PLAIN ENGLISH:
// - This function initializes a complete, ordered deck of 52 cards
// - Each card is represented by a rank and a suit
// - These arrays will later be shuffled in Section 5 to randomize the deck



//SECTION 5) ----- SHUFFLE CARDS
void shuffle_deck(const char* deckRanks[52], char deckSuits[52])
{
	for (int i = 51; i > 0; i--)
	{
		int j = rand() % (i + 1);
		const char* tr = deckRanks[i];
		char ts = deckSuits[i];
		deckRanks[i] = deckRanks[j];
		deckSuits[i] = deckSuits[j];
		deckRanks[j] = tr;
		deckSuits[j] = ts;
	}
}
//KEY ASPECTS:
// - deckRanks[] and deckSuits[] the parallel arrays must be swap to keep the card order correct 
// - Only POINTERS and CHAR values are swapped, not string are copeid or recreated
// - rand() % (i+1) picks a random card from teh remaining unshffled portion
// - loop runs backwaards so each position gets exactly one random swap

//PLAIN ENGLISH:
// - Go through the deck one position at a time from back to front
// - For each card, pick a random card from the ones not yet shuffled
// - Swap them so the deck becomes uflly randomized 
// - Makes sure the rank an suit stay paired together (dont want to get a 2A, 2A, 2D, 2H WHERES THE CLUB keeping in line)





//SECTION 6) ----- Dealing Cards
void deal_card(const char* deckRanks[52], const char deckSuits[52], int* top, const char** outRank, char* outSuit)
{
	if (*top >= 52) //if top card is 52 or mor wve doet every card in the deck>>>no caards left, so return ?as a placeholder
	{
		*outRank = "?"; *outSuit = '?';
		return;
	}

	//Otherwise deal the current top card>>>Output the rank and suit into outRank/Suit
	*outRank = deckRanks[*top];
	*outSuit = deckSuits[*top];
	(*top)++;
}
//KEY ASPECTS:
// - Top is an index tracks which card in the deck gets dealt next
// - deckRanks[] and deckSuit[] ar aprrallel arrays, si grabbing bith at ubdex tio guves ys be full card
// - No new string are created, only POINTES to exiting rank litaells are assigned
// - After givign hte card we icnremtn top so next call gives next card

//PLAIN ENGLISH:
// - Basically: "waht care are we on? Heri it is Okay move to teh next one"
// - Top tells us which card to deal, and gts bumd each time
// - outRank and outSuit are the variables on teh alleer wher we stor the deal card so this funciton fulls those in directly
// - If we used the whole deck we don wat to crash so we hadn back ?
// - This function is litllary the act of draing a card form teh deck




//SECTION 7 -------- Pretty printing 
void print_hand(const char* who, const char* ranks[], const char suits[], int count, int hide_first)
{
	printf("%s: ", who);
	for (int i = 0; i < count; i++)
	{
		if (i == 0 && hide_first) printf("[hidden] ");

		else
			printf("%s%c ", ranks[i], suits[i]); /* %s for rank string, %c for suit>>>2A,7D */
	}
	if (!hide_first) printf("(=%d)", hand_value(ranks, count));
	printf("\n");
}
//KEY ASPECTS:
// - for loop just prints each card one at a time
// - rank[] and suits[] are parrallel arrays jsut like the deck 
// - count is how many cards are currently in teh player hand
// - hide first is saaying that 0 = dealer first card is hidden ie the 0 from for loop and subsequent cards are displayed

//PLAIN ENGLISH:
// - Were looping throgh the palers and dealers cards to print them
// - If this is the dealer and were suppose to hide first care we fake it and say hidden>>>Otherwise print normally
// - Later on when its time to reavel the dealers cards we can call thsis with hide_first





//SECTIN 8 -------- Dealer: hit until 17; hit soft-17  
void dealer_play(const char* deckRanks[52], const char deckSuits[52], int* top, const char* dRanks[], char dSuits[], int* dCount)
{
	for (;;) //Infiite loop we break it manually
	{
		int v = hand_value(dRanks, *dCount);
		int soft = is_soft_total(dRanks, *dCount);
		if (v < 17 || (v == 17 && soft)) //dealer must keep going till either condition of the BOOLEAN OR EXPRESSION is TRUE
		{
			const char* r;
			char s;
			deal_card(deckRanks, deckSuits, top, &r, &s);

			if (*r == '?') //no cards left in deck will never happen dont think
				break;
			dRanks[*dCount] = r;
			dSuits[*dCount] = s;
			(*dCount)++; //Increase count of cards
		}
		else
			break;//deaer stands 
	}
}
//KEY ASPECTS:
// - This is the dealers full decison making loop for all things card related
// - We got dealer HAVING TO HIT NO OPTIONS on soft 17 or any total that is less than 17
// - hand_value gives the total, is_soft_total checking if the total of 17 is soft 
// - REMEMBER SOFT 17 MEANS ANY HAND THAT TOTAL 17 WITH AN ACE COUNTED AS 11
// - for loop inifite we break when dealer should stand
// - deal_card fill r and s wh the next card then we stor thenm in dRank and dSuit
// - dCount tracks how many ards the dealer currently has

//PLAIN ENGLISH:
// - Keep checking the dealers hand total
// - If the rules say the dealer has to hit, draw a card and add it to the dealers hand
// - If the rules say stand, breaks loop
// - Deraler keeps hitting until reaching a hadn of 17 or higher
// - Sof 17 is when dealer must take another card





//SECTION 9 -------- Input helper  
static void flush_line(void)
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}
//KEY ASPECTS:
// - we are clearing leftover input from keyboard buffer
// - getchar reads onc character at a time
// - while loop keeps puulling characters until it fids '\n' the enter key or EOF
// - Prevents problems where old input messes with the next user promp


//PLAIN ENGLISH:
// - Funciton empties th input line so nothin extraa is left behind
// - It keeps reading characters until it reaches the end of line
// - Basicllay throwing away anything near typed after teh first input 
// - Avoids issue where the next input reads the wrogn leftover character 





//SECTION 10 -------- MAIN: ENTIRETY OF BLACKJACK
int main(void)
{
	srand((unsigned)time(NULL)); //Seeded randomizer

	const char* deckRanks[52];	/* pointers to string literals like "10","J","A" */
	char deckSuits[52];			//each suit in a single char
	int top = 0;				//index of the next card to deal 

	init_deck(deckRanks, deckSuits);//fills deck with ranks/values and suits
	shuffle_deck(deckRanks, deckSuits);//randomize the deck were calling now go to the functions

	int bankroll = 100000;//your moneys
	const int baseBet = 100;//betting value per round

	printf_s("=== Blackjack (\"10\" supported) * Dealer hits soft 17 * Double Down allowed === ");//Means strings supports 10 as this is two characters being one rather than two seperate characters

	for (;;) //infinity loop to repeat game until player says so by saying no more
	{
		if (bankroll < baseBet)//if you have less money than your bet ie your broke
		{
			printf("Bankroll too low. Final: %d\n", bankroll); break;
		}
		if (top > 40) //this part is essetially after playing so many cards from top it reshuffles in this case if we played 40 cards in a round (think we used 4 2s, 4 3s, 4 aces...)
		{
			init_deck(deckRanks, deckSuits);
			shuffle_deck(deckRanks, deckSuits);
			top = 0;
			puts("\n-- Shuffling new deck --");
		}
		int bet = baseBet;
		printf("\nBankroll: %d | Bet: %d\n", bankroll, bet);

		/* Hands as arrays of rank strings + suit chars */
		//Player and Dealer hands: up tp 12 possible cards in worse case scenario
		const char* pRanks[12]; char pSuits[12]; int pCount = 0;
		const char* dRanks[12]; char dSuits[12]; int dCount = 0;

		//Initial deal>>>player gets 2 cards and so does dealer but rememebr that dealers first is hidden
		deal_card(deckRanks, deckSuits, &top, &pRanks[pCount], &pSuits[pCount]); pCount++;
		deal_card(deckRanks, deckSuits, &top, &dRanks[dCount], &dSuits[dCount]); dCount++;
		deal_card(deckRanks, deckSuits, &top, &pRanks[pCount], &pSuits[pCount]); pCount++;
		deal_card(deckRanks, deckSuits, &top, &dRanks[dCount], &dSuits[dCount]); dCount++;

		print_hand("Dealer", dRanks, dSuits, dCount, 1);//first card hidden for the dealer
		print_hand("You", pRanks, pSuits, pCount, 0);//showing all for me
		/* Player loop (Double Down only when exactly 2 cards) */


		//---------------------------------------
		//PLAYER DECISIONS (HIT, STAND, DOUBLE)
		//---------------------------------------
		for (;;)
		{
			int pv = hand_value(pRanks, pCount);

			if (pv == 21)
			{
				puts("21!");
				break; //perfect hand natural 21
			}
			if (pv > 21) {
				printf("You bust (%d). Dealer wins.\n", pv);
				bet = -bet;//losing money
				goto settle;//NEW CODE PIECE>>>menas to skip to end oif round money to update ie bankroll aat end of code
			}

			int canDouble = (pCount == 2);//saying you got two cards>>>rule for doubles only availible in opening round you lose this on secondary and terchiary runs

			if (canDouble)
				printf("[H]it, [S]tand, or [D]ouble? ");
			else
				printf("[H]it or [S]tand? ");

			int ch = getchar();
			while (ch == '\n') ch = getchar();

			if (ch == 'H' || ch == 'h')
			{
				const char* r; char s;
				deal_card(deckRanks, deckSuits, &top, &r, &s);

				pRanks[pCount] = r;
				pSuits[pCount] = s;
				pCount++;

				print_hand("You", pRanks, pSuits, pCount, 0);
			}
			else if (ch == 'S' || ch == 's')
			{
				break;//STOPS PLAYER TURN BC STAND
			}
			else if ((ch == 'D' || ch == 'd') && canDouble)
			{
				bet *= 2;
				printf("You double down! New bet: %d\n", bet);

				const char* r;
				char s;
				deal_card(deckRanks, deckSuits, &top, &r, &s);
				pRanks[pCount] = r;
				pSuits[pCount] = s;
				pCount++;

				print_hand("You", pRanks, pSuits, pCount, 0);

				int t = hand_value(pRanks, pCount);
				if (t > 21)
				{
					printf("You bust (%d). Dealer wins.\n", t);
					bet = -bet; goto settle;
				}
				break; //auto-stand>>>after doubling
			}
			else
			{
				puts("Please type H, S, or D."); flush_line();
			}
		}

		//------------------------------
		///DEALERS TURN
		//------------------------------
		puts("\nDealer reveals:");
		print_hand("Dealer", dRanks, dSuits, dCount, 0);//now we show the first card no longer hidden

		dealer_play(deckRanks, deckSuits, &top, dRanks, dSuits, &dCount);

		//COMPARING HANDS PV PLAYER VALUE VS DV DEALER VALUE
		print_hand("Dealer", dRanks, dSuits, dCount, 0);
		{
			int pv = hand_value(pRanks, pCount);
			int dv = hand_value(dRanks, dCount);

			if (dv > 21)
			{
				printf("Dealer busts (%d). You win!\n", dv);
			}
			else if (pv > dv)
			{
				printf("You win %d vs %d!\n", pv, dv);
			}
			else if (pv < dv)
			{
				printf("Dealer wins %d vs %d.\n", dv, pv);
				bet = -bet;
			}
			else
			{
				puts("Push."); bet = 0;
			}
		}

	settle://UPDATE BAMKROLL NO MATTER WHAT HAPPENS 
		bankroll += bet;
		printf("Round result: %s% d | New bankroll: %d\n", (bet == 0) ? "±" : (bet > 0 ? "+" : ""), bet, bankroll);
		printf("\nPlay again? (y/n) ");

		int a = getchar();
		while (a == '\n') a = getchar();

		if (!(a == 'y' || a == 'Y'))
			break;

		flush_line();
	}

	printf("\nThanks for playing! Final bankroll:%d\n", bankroll);
	return 0;
}
//KEY ASPECTS:
// - NEW CODE USED HERE (goto) - of which is basically a one way jump within the code, no return just goto that place do the action then contiune the code as if nothing happened whilst mainitng the effect of what happened
//		- When player busts jumps to settle
//		- Adjust bankroll
//		- then program contuines fom that settle as if it was a natural next piece of code 
// - ENTORE GAME HERE of which everythings ele supports this ie bunch of functions or as ive refered to as sections
// - Deck initlized > shuffled > go until we use 40 cards > reshuffle
// - Player and dealer hands parallel 
// - First deal 2 cards each dealers first is hidden>player get options hit stand double
// - player bust round over then 'goto settle'
// - dealer reveals hidden card the the special rules from section 8 about hitting <17, hit on soft 17 and standing when greater than 17
// - Compare those hands>adjsut backroll accordingly
// - Play agian???
// - Loop ends when player no longer wishes to 'no' or bankroll is less than betting 


//PLAIN ENLISH:
// - Shuffle deck
// - Give you two cards and the dealer two cards (dealers first is hidden)
// - Hit/stand/double
// - If bust end round
// - dealer reveals and uses their rules
// - Whoever has the better hand wins money
// - Update bankroll accordinly 
// - Player contiune game to next round or leave (end it)
// - deck reshuffles when necessary 
// - repeat entire game 

