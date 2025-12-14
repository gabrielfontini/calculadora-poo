#include "DisplayLucas.hpp"
#include <iostream>
const char*s[][5]={{"████","█  █","█  █","█  █","████"},{"   █","   █","   █","   █","   █"},{"████","   █","████","█   ","████"},{"████","   █","████","   █","████"},{"█  █","█  █","████","   █","   █"},{"████","█   ","████","   █","████"},{"████","█   ","████","█  █","████"},{"████","   █","   █","   █","   █"},{"████","█  █","████","█  █","████"},{"████","█  █","████","   █","████"}};
DisplayLucas::DisplayLucas()=default;
void DisplayLucas::addDigit(Digit d){ if(erro||buffer.size()>=MAX_DIGITS)return; buffer.push_back('0'+d); this->refresh(); }
void DisplayLucas::setDecimalSeparator(){ if(!erro&&!temDecimal&&buffer.size()<MAX_DIGITS){buffer.push_back('.');temDecimal=true;} this->refresh(); }
void DisplayLucas::clear(){ buffer.clear();erro=negativo=memoria=false;temDecimal=false; this->refresh(); }
void DisplayLucas::setMemory(){ memoria=true; this->refresh(); }
void DisplayLucas::setSignal(Signal signal){ negativo= NEGATIVE == signal; }
void DisplayLucas::setError(){ erro=true; this->refresh(); }
void DisplayLucas::refresh(){
    Console::clearScreen(); Console::setCursor(1,1);
    if(memoria)std::cout<<"M";
    if(erro){Console::setCursor(5,1);std::cout<<"E";Console::setCursor(8,1);return;}
    int o=4;if(negativo){Console::setCursor(3,1);std::cout<<" -";}
    for(size_t i=0;i<buffer.size();i++){
        char c=buffer[i];
        if(c>='0'&&c<='9'){for(int r=0;r<5;r++){Console::setCursor(r+1,i*6+o);std::cout<<s[c-'0'][r];}}
        else if(c=='.'){Console::setCursor(5,i*6+2+o);std::cout<<"█";}
    }
    Console::setCursor(8,1);
}
