#include "util.h"
#include<iostream>
//using namespace std;

std::map<User, std::pair<Sat, Color>> solve(
    const std::map<User, Vector3>& users,
    const std::map<Sat, Vector3>& sats){

     //vectors and maps
    std::map<User, std::pair<Sat, Color>> solution;
    std::map<int,char> user_color;
    std::vector<char> colors = {'A','B','C','D'}; //available colors 
    std::vector<int> user_order; //users within 45 degrees 

    //other variables 
    Vector3 vector_relative_to_user; //vector sat relative to user 
    Vector3 sat_pos;
    Vector3 userNormal; //user verctor normal to earth passin 0,0,0
    float angle_user_user;
    int solCount = 0;
    int user;
    int usr;
    float angleDegrees;
    int angleBetweenUsers = 0;

    for(auto it = sats.begin(); it!=sats.end();++it){//iterate over the sats and find nearby compatible users
        int sat = it->first;
        sat_pos = it->second;  
        for(auto itr=users.begin();itr!=users.end();++itr){//list of all users everywhere 
            //check to see if the angle the user sees the satelite is within 45degrees
            user = itr->first;
            vector_relative_to_user = (it->second - itr->second);//vector sat to user 
            angleDegrees = acos(itr->second.unit().dot(vector_relative_to_user.unit())/itr->second.unit().mag()*vector_relative_to_user.unit().mag())*(180/PI);
            if(std::abs(angleDegrees)<=45){
               //save the users that see the satelite at 45 degrees
                user_order.push_back(user);
            }
        }

        //solution goes here 
        //if users are within 10 degrees of each other use different colors
    
        //count angles between users
        solCount = 0;
        for(int k = user_order.size()-1; k>=0; k--){
            usr = user_order[k];
                for(auto itrS = user_color.begin(); itrS!=user_color.end();++itrS){//first user will skip this for loop map is empty!
                    if(sat_pos.angle_between(users.at(usr),users.at(itrS->first))<10){ //if any of the users within 45 degree and cur user are less than 10
                        //remove the taken color from the vector 
                        for(int i = 0; i<colors.size();i++){
                            if(itrS->second == colors[i]){
                                //std::cout<<"Deleting: "<<colors[i]<<std::endl;
                                colors.erase(colors.begin() + i); 
                                break; //once found no need to check the rest 
                            }
                        }
                    }
                }
                if(!colors.empty()){
                    if(solCount>=32){solCount=0;break;}//sat can only make 32 connections 
                    else{//if more connections can be formed 
                        //if user is already connected to sat no need to override it
                        auto found = solution.find(usr);
                        if(found == solution.end()){
                            solution[usr] = std::make_pair(sat,colors[0]);
                            user_color[usr] = colors[0];
                            solCount++; 
                        }
                    }
                }       
            colors = {'A','B','C','D'}; //reset available colors 
        }

        //clear the maps 
        user_color.clear();
        user_order.clear();
        }
        

    return solution;
}
