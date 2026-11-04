#include <bits/stdc++.h>
using namespace std; 

struct Suit{
    int rank ; 
    bool color; // 0 for black (spade, club), 1 for red (heart, diamond)

    Suit( int ra , bool co ) : rank(ra), color(co) {}
}; 

struct card{
    Suit* s ; 
    int value ; // card ranges from 2-10 then J, Q, K, A as 11, 12, 13, 14
    card( Suit *s , int value){
        this->s = s ; 
        this->value = value ; 
    }
} ; 

Suit* spade   = new Suit(4, 0) ; // Spades: rank 4, black (0)
Suit* heart   = new Suit(3, 1) ; // Hearts: rank 3, red (1)
Suit* diamond = new Suit(2, 1) ; // Diamonds: rank 2, red (1)
Suit* club    = new Suit(1, 0) ; // Clubs: rank 1, black (0)

vector<Suit*> suits = { spade , heart , diamond , club } ; 
vector<int> ranks = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14} ; 

map<int, string> suitMap = { {4, "Spades"}, {3, "Hearts"}, {2, "Diamonds"}, {1, "Clubs"} } ;

// Compare cards by value ascending to sort cards inside a single hand
bool compareCardAsc(const card &a, const card &b){
    if( a.value != b.value ) return a.value < b.value ; 
    return a.s->rank < b.s->rank ; 
}

// Compare which card is stronger (value first, then suit)
bool isCardStronger(const card &a, const card &b){
    if( a.value != b.value ) return a.value > b.value ; 
    return a.s->rank > b.s->rank ; 
}

bool isSequence(const card &a, const card &b, const card &c){
    // Assumes a, b, c are sorted in ascending order of value
    if( a.value + 1 == b.value && b.value + 1 == c.value ) return true ; 
    if( c.value == 14 ) {
        if( a.value == 2 && b.value == 3 ) return true ;  // A-2-3
    }
    return false ;
}

bool isSameSuit(const card &a, const card &b, const card &c){
    return ( (a.s->rank == b.s->rank) && (b.s->rank == c.s->rank) );
}

bool isTrio(const card &a, const card &b, const card &c){
    return ((a.value == b.value ) && (b.value == c.value)) ;
}

bool isColor(const card &a, const card &b, const card &c){
    return ((a.s->color == b.s->color ) && (b.s->color == c.s->color )) ;
}

bool isPair(const card &a, const card &b, const card &c){
    return ((a.value == b.value ) || (b.value == c.value ) || (a.value == c.value )) ;
}

int getHand(const card &a, const card &b, const card &c){
    if( isTrio(a, b, c) ) return 6; // trio
    if( isSameSuit(a, b, c) ){
        if( isSequence(a, b, c) ) return 5; // pure seq 
        else return 4; // flush
    }
    if( isSequence(a, b, c) ) return 4; // sequence
    if( isColor(a, b, c) ) return 3;    // color
    if( isPair(a, b, c) ) return 2;     // pair
    return 1 ;                          // high card 
}

struct hand{ 
    vector<card> cards ;
    int handType ;
    hand( card a, card b, card c){ 
        cards = {a, b, c} ; 
        sort(cards.begin(), cards.end(), compareCardAsc) ; 
        handType = getHand(cards[0], cards[1], cards[2]) ; 
    } 
};

int seqRank(const hand &h){
    // A-K-Q is the highest sequence
    if( h.cards[0].value == 12 && h.cards[1].value == 13 && h.cards[2].value == 14 ) return 150 ;
    // A-2-3 is second highest sequence in Teen Patti
    if( h.cards[0].value == 2 && h.cards[1].value == 3 && h.cards[2].value == 14 ) return 140 ;
    if( h.cards[0].value == 2 && h.cards[1].value == 13 && h.cards[2].value == 14 ) return 139 ;
    return h.cards[2].value * 10 ;
}

bool largerSeq(const hand &a, const hand &b){
    int ra = seqRank(a) ; 
    int rb = seqRank(b) ; 
    if( ra != rb ) return ra > rb ; 
    return isCardStronger(a.cards[2], b.cards[2]) ; 
}

void compare( vector<hand> &hands){
    sort(hands.begin() , hands.end() , [&](const hand &a , const hand& b){
        if(a.handType != b.handType) return a.handType > b.handType ; 

        if(a.handType == 5 || a.handType == 4) {
            return largerSeq(a , b) ; 
        } else {
            // Compare highest cards down to lowest, then suit
            if( a.cards[2].value != b.cards[2].value ) return a.cards[2].value > b.cards[2].value ;
            if( a.cards[1].value != b.cards[1].value ) return a.cards[1].value > b.cards[1].value ;
            if( a.cards[0].value != b.cards[0].value ) return a.cards[0].value > b.cards[0].value ;
            return a.cards[2].s->rank > b.cards[2].s->rank ; 
        }
    }) ;
}

mt19937 rng(random_device{}());

int randomNumber(int l, int r) {
    uniform_int_distribution<int> dist(l, r); // uniform dist cuz each no has equal chance to appear and same goes for suit 
    return dist(rng);
}
set<pair<int,int>> present ; 
void distribute( vector<hand> &hands, int numPlayers = 3){
    
    hands.clear();
    for( int p = 0 ; p < numPlayers ; p++){
        vector<card> pHand ; 
        for(int c = 0 ; c < 3; c++){
            pair<int,int> draw = {randomNumber(0, 3), randomNumber(2, 14)} ;
            while(present.count(draw)){
                draw = {randomNumber(0, 3), randomNumber(2, 14)} ;
            } 
            present.insert(draw) ;
            card cardDrawn = {suits[draw.first] , draw.second} ; 
            pHand.push_back(cardDrawn) ; 
        }
        hands.push_back(hand(pHand[0], pHand[1], pHand[2])) ;

        cout << "Player " << p << ": "  << suitMap[hands[p].cards[0].s->rank] << " " << hands[p].cards[0].value << " "
             << suitMap[hands[p].cards[1].s->rank] << " " << hands[p].cards[1].value << " "
             << suitMap[hands[p].cards[2].s->rank] << " " << hands[p].cards[2].value << endl;
    }
}



int main(){
    hand Myhand = { card(spade, 14), card(club, 14), card(heart, 14)};
    present.insert({{0, 14}, {1, 14}, {3, 14}}) ;
    vector<hand> hands; 
    distribute(hands, 3); 
    hands.push_back(Myhand) ; 

    compare(hands); 

    cout << "\nWinner: " 
         << suitMap[hands[0].cards[0].s->rank] << " " << hands[0].cards[0].value << " "
         << suitMap[hands[0].cards[1].s->rank] << " " << hands[0].cards[1].value << " "
         << suitMap[hands[0].cards[2].s->rank] << " " << hands[0].cards[2].value << endl;

    return 0;
}
