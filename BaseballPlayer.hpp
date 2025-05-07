//
// Created by diogenes on 5/7/25.
//

#ifndef BASEBALLPLAYER_HPP
#define BASEBALLPLAYER_HPP
#include <array>
#include <string>
#include <unordered_map>


struct BaseballPlayer {
    ////////////////
    //General Stats
    ////////////////
    std::string name_; //You guessed it!
    signed char speed_; //How fast the player can run
    signed char morale_; //Yeah, it's through the floor
    std::unordered_map<BaseballPlayer*, signed char> relationship_; //How highly (or lowly) a player thinks of another
    //TODO: Personalities?
    //TODO: Traits?

    ////////////////
    //Batting Stats
    ////////////////
    signed char power_; //How hard the dinger will ding
    signed char contact_; //How easy it is to hit the dingers
    signed char favorability_; //How likely it is to NOT fly directly into a fielder's glove or be foul
    ////////////////
    //Pitching
    ////////////////
    signed char stamina_; //How much more the pitcher can pitch
    signed char accuracy_; //Take a guess
    signed char velocity_; //How fast the fastballs are
    signed char trickiness_; //How curvy the curveballs are
    std::array<struct pitch *, 8> pitches_; //the repertoire of the pitcher
    ////////////////
    //Fielding
    ////////////////
    signed char catchiness_; //How likely a player is to catch a given fly ball
    signed char ugliness_; //How likely a player is to catch a difficult catch
    signed char coordination_; //How well a player can pass to a teammate

};



#endif //BASEBALLPLAYER_HPP
