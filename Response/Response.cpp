#include "Response.hpp"


std::string response::makeResponse(){
    if(req.methode == "Post")
        handlePOST();
    // if(req.methode == "Get")
    //     handelGet();
    // if(req.methode == Delet)
    //     hendelDelet();
}
