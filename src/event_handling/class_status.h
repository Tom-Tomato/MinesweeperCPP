
#pragma once




class cStatus
{
    private:
    void set(bool ready, bool playing, bool won, bool lost);
    
    
    public:
    bool ready = true;
    bool playing = false;
    bool won = false;
    bool lost = false;
    bool isOver() 
    {
        return(won||lost);
    }


    void setReady()
    {
        set(true,false,false,false);
    }
    void setPlaying()
    {
        set(false,true,false,false);
    }
    void setWon()
    {
        set(false,false,true,false);
    }
    void setLost()
    {
        set(false,false,false,true);
    }
};