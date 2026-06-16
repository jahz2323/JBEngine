#include <Core/Scene/Object.hpp>
using namespace std;
using namespace glm; 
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
        unsigned char r = (unsigned char)HexadecimalToDecimal(ascii.substr(0, 2));
    	unsigned char g = (unsigned char)HexadecimalToDecimal(ascii.substr(2, 2));
    	unsigned char b = (unsigned char)HexadecimalToDecimal(ascii.substr(4, 2));
    
        // Normalise values from 255 -> 1.0 
        r = MinMax(r, 0, 255);
        g = MinMax(g, 0, 255);
        b = MinMax(b, 0, 255);

        cout<< "R: " << (float)r << "G: " << (float)g << "B: " << (float)b << endl;


    	return vec4((float)r,(float)g,(float)b, 1.0f); // returns (float values ranged 0-1)
    }
}



void Shape2D::setColor(const string &c){
    this->color = (Color::convertFromASCII(c)); 
}

bool Shape2D::isStatic(){ 
    return this->static_state; 
}

float Square::getWidth(){
    return this->width; 
}

float Square::getHeight(){
    return this->height; 
}

float Square::getArea() {
    return (this->getWidth() * this->getHeight()); 
}

float Square::getPerimeter(){ 
    return (2.0*this->getWidth() + 2.0*this->getHeight()); 
}

Mesh Square::generateMesh(){
   Mesh mesh; 
   mesh.vertices.reserve(4); 
   mesh.indices.reserve(6); 
   float w = this->getWidth() * 0.5f; 
   float h = this->getHeight() * 0.5f;

   /**
    * (-w, h)   (w,h)
    * x ----> x 
    * |        |
    * |         |
    * x ------> x 
    * (-w,-h)  (w, -h)
    */
   mesh.vertices = {
    {vec3(-w/2, -h/2, 0.0f), color, vec2(0,0)},
    {vec3( w/2, -h/2, 0.0f), color, vec2(1,0)},
    {vec3(w/2,  h/2, 0.0f),  color, vec2(1,1)},
    {vec3(-w/2,  h/2, 0.0f), color, vec2(0,1)}
    };
   mesh.indices = { 
    0,1,2, 
    0,2,3
   }; 
   return mesh; 
}


float Circle::getRadius(){
    return this->radius; 
}

float Circle::getArea(){ 
    return (pow(this->getRadius(),2) * pi<float>());
}

float Circle::getPerimeter() {
    return 2.0* (this->getRadius()* pi<float>()); 
}

Mesh Circle::generateMesh(){
    Mesh mesh; 
    // cx,cy, 
    mesh.vertices.emplace_back(
        vec3(getPosition().x, getPosition().y, 0.0f), color, texcoord);
   
    for (int start = 0; start < this->faces; start++){
        float theta = 2.0f * pi<float>() * start / this->faces; 
        float x = this->radius * cosf(theta); 
        float y = this->radius * sinf(theta); 
        mesh.vertices.emplace_back(
            vec3(getPosition().x + x, getPosition().y + y, 0.0f),color, texcoord);
    }

    return mesh; 
}

float Triangle::getArea()
{
    /**
     * Ref g4g
     * Cross product between Axb = |A|B| * sin(theta) where theta is the angle between the two vectors 
     * get determinant 
     * 
     */
    vec3 e0 = (v1-v0); 
    vec3 e1 = (v2-v0); 
    return 1/2 * length(cross(e0,e1));     
}

float Triangle::getPerimeter() 
{
    vec3 e0 = abs(v1-v0); 
    vec3 e1 = abs(v2-v0); 
    vec3 e2 = abs(v2-v1); 
    return length((e0+e1+e2)); 
}

Mesh Triangle::generateMesh()
{
    Mesh mesh;
    mesh.vertices.reserve(3);
    mesh.indices.reserve(3); 
    mesh.vertices = {
        {v0, color,{0,0}},
        {v1, color,{1,0}},
        {v2, color,{0,1}}
    }; 
    mesh.indices = {
        0,1,2
    }; 
    return mesh;
}
