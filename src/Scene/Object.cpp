#include <Core/Scene/Object.hpp>
using namespace std;
using namespace glm; 

/**
 * Color
 * 
 */
int Color::HexadecimalToDecimal(string hex) {
	int hexLength = hex.length();
	double dec = 0;

	for (int i = 0; i < hexLength; ++i)
	{
		char b = hex[i];

		if (b >= 48 && b <= 57)
			b -= 48;
		else if (b >= 65 && b <= 70)
			b -= 55;

		dec += b * pow(16, ((hexLength - i) - 1));
	}

	return (int)dec;
}

float Color::MinMax(float x, float min=0, float max = 255.0f){
    // x' = (x-min(x))/ (max(x) - min(x))
    return (x-min)/(max -min); 
}

/**
 * Convert incoming string -  (
 * (ascii to dec)
 * (Hex to binary) 
 */
vec4 Color::convertFromASCII(string ascii){ 
    int base = 16;
    char *endptr;

    //check if length is 6 - 
    if(ascii.length() != 7 && ascii[0] != '#') {
        cout << "Not a valid, Must be in Hex color format... COLOURING OBJECT IN #FFFFFF" << endl;  
        // Color object white 
        return vec4(1.0f,1.0f,1.0f,1.0f); 
    }
    // check for invalid characters 
    else{
        // erase # 
        ascii.erase(0,1);

        // convert string hex to decimal 
        unsigned char hexR = (unsigned char)HexadecimalToDecimal(ascii.substr(0, 2));
    	unsigned char hexG = (unsigned char)HexadecimalToDecimal(ascii.substr(2, 2));
    	unsigned char hexB = (unsigned char)HexadecimalToDecimal(ascii.substr(4, 2));
    
        // Normalise values from 255 -> 1.0 
        float r = MinMax(hexR, 0, 255);
        float g = MinMax(hexG, 0, 255);
        float b = MinMax(hexB, 0, 255);

        //cout<< "R: " << (float)r << "G: " << (float)g << "B: " << (float)b << endl;
    	return vec4(r, g, b, 1.0f); // returns (float values ranged 0-1)
    }
}

/**
 * Object 
 * 
 */

glm::mat4 Object::getModelMatrix()
{
    if (state == DIRTY) 
    {
        glm::mat4 transform = glm::mat4(1.0f); 
        //translate 
        transform = glm::translate(transform, position);
        //rotation 
        transform = glm::rotate(transform, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
        transform = glm::rotate(transform, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        transform = glm::rotate(transform, glm::radians(rotation.z), glm::vec3(1.0f, 0.0f, 1.0f));

        //scale 
        transform = glm::scale(transform, scale); 

        modelMatrix = transform; 
        state = CLEAN; 
    }
    return modelMatrix; 
}


void Object::setColor(const string &c){this->color = (Color::convertFromASCII(c)); }


/**
 * Square
 * 
 */
float Square::getWidth(){return this->width; }
float Square::getHeight(){return this->height; }
float Square::getArea() {return (this->getWidth() * this->getHeight()); }
float Square::getPerimeter(){ return (2.0*this->getWidth() + 2.0*this->getHeight()); }


/**
 * Circle
 */

float Circle::getRadius(){return this->radius; }
float Circle::getArea(){ return (pow(this->getRadius(),2) * pi<float>());}
float Circle::getPerimeter() {return 2.0* (this->getRadius()* pi<float>()); }

/**
 * Triangle
 * 
 */

float Triangle::getArea()
{
    /**
     * Ref g4g
     * Cross product between Axb = |A|B| * sin(theta) where theta is the angle between the two vectors 
     * get determinant 
     * 
     */
    glm::vec3 e0 = (v1-v0); 
    glm::vec3 e1 = (v2-v0); 
    return 0.5f * length(cross(e0,e1));     
}

float Triangle::getPerimeter() 
{
    glm::vec3 e0 = abs(v1-v0); 
    glm::vec3 e1 = abs(v2-v0); 
    glm::vec3 e2 = abs(v2-v1); 
    return length((e0+e1+e2)); 
}


float Cube::getVolume() const{
    return (width*height*depth); 
}