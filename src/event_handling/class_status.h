
#pragma once




class cStatus
{
    private:
    void set(bool r, bool p, bool w, bool l)
    {
        ready=r;
        playing=p;
        won=w;
        lost=l;
    };
    
    
    public:
    bool ready = true;
    bool playing = false;
    bool won = false;
    bool lost = false;
    bool isOver() const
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