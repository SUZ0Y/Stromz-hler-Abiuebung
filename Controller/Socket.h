
#pragma once

class Socket
{
private:
    std::string remoteHostIP;
    int remotePort;
 

public:

    Socket(std::string remoteHostIP, int remotePort) {
        this->remoteHostIP = remoteHostIP;
        this->remotePort = remotePort;
     
    }

 
    bool connect() {
       
        return true;
    }

    
    int dataAvailable() { return 0; } // Nicht Teil der Implementierung 2.3

    int read() { return -1; } // Nicht Teil der Implementierung 2.3

    int read(char* b, int len) { return -1; } // Nicht Teil der Implementierung 2.3

 
    std::string readLine() { return ""; } // Wird in 2.3 nicht gebraucht (nur in 2.4)

   
    void write(int value) {} // Nicht Teil der Implementierung 2.3


    void write(const char* b, int len) {} // Nicht Teil der Implementierung 2.3

   
    void write(std::string s) {
        
    }

  
    void close() {
      
    }
};