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

 /**
 * @returns void 
 * @param vec of glm::vec2 texture coordinates, starting from bottom left
 * in place modify the mesh vertices object, per vertice - contains one vec2 component 
 */
void Object::setTextureCoordinates(vector<glm::vec2>& coords)
{   
    // use min amount between vertices count and provided coords to ensure no out of bounds 
    size_t count = std::min(this->mesh.vertices.size(), coords.size()); 

    for (size_t i =0; i <count; ++i)
    {
        this->mesh.vertices[i].texcoord = coords[i];
    }
}

void Object::setColor(const string &c){this->color = (Color::convertFromASCII(c)); }
/**
 * Shape2D 
 */


/**
 * Square
 * 
 */
float Square::getWidth(){return this->width; }
float Square::getHeight(){return this->height; }
float Square::getArea() {return (this->getWidth() * this->getHeight()); }
float Square::getPerimeter(){ return (2.0*this->getWidth() + 2.0*this->getHeight()); }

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
    {vec3(-w, -h, 0.0f), color, vec2(0,0)},
    {vec3( w, -h, 0.0f), color, vec2(1,0)},
    {vec3(w,  h, 0.0f),  color, vec2(1,1)},
    {vec3(-w,  h, 0.0f), color, vec2(0,1)}
    };
   mesh.indices = { 
    0,1,2, 
    0,2,3
   }; 
   return mesh; 
}


/**
 * Circle
 */

float Circle::getRadius(){return this->radius; }
float Circle::getArea(){ return (pow(this->getRadius(),2) * pi<float>());}
float Circle::getPerimeter() {return 2.0* (this->getRadius()* pi<float>()); }

Mesh Circle::generateMesh(){
    Mesh mesh; 
    mesh.vertices.reserve(this->faces + 1);

    // Center point vertex
    mesh.vertices.emplace_back(glm::vec3(0.0f), color, texcoord);
   
    for (int start = 0; start < this->faces; start++) {
        float theta = 2.0f * glm::pi<float>() * start / this->faces; 
        float x = this->radius * cosf(theta); 
        float y = this->radius * sinf(theta); 
        
        mesh.vertices.emplace_back(glm::vec3(x, y, 0.0f), color, texcoord);
    }

    // Generate indices for the fan layout
    mesh.indices.reserve(this->faces * 3);
    for (int i = 1; i <= this->faces; i++) {
        mesh.indices.push_back(0);
        mesh.indices.push_back(i);
        mesh.indices.push_back((i % this->faces) + 1);
    }

    return mesh;
}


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

Mesh Cube::generateMesh()
{
    Mesh mesh; 
    mesh.vertices.reserve(20); 
    mesh.indices.reserve(20); 
    mesh.vertices = {
        // Back Face (Positions, Color, TexCoords)
        { glm::vec3( 0.5f, -0.5f, -0.5f), color, glm::vec2(1.0f, 0.0f) },
        { glm::vec3(-0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 0.0f) },
        { glm::vec3( 0.5f,  0.5f, -0.5f), color, glm::vec2(1.0f, 1.0f) },
        { glm::vec3( 0.5f,  0.5f, -0.5f), color, glm::vec2(1.0f, 1.0f) },
        { glm::vec3(-0.5f,  0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f) },
        { glm::vec3(-0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 0.0f) },

        // Front Face
        { glm::vec3(-0.5f, -0.5f,  0.5f), color, glm::vec2(0.0f, 0.0f) },
        { glm::vec3( 0.5f, -0.5f,  0.5f), color, glm::vec2(1.0f, 0.0f) },
        { glm::vec3( 0.5f,  0.5f,  0.5f), color, glm::vec2(1.0f, 1.0f) },
        { glm::vec3( 0.5f,  0.5f,  0.5f), color, glm::vec2(1.0f, 1.0f) },
        { glm::vec3(-0.5f,  0.5f,  0.5f), color, glm::vec2(0.0f, 1.0f) },
        { glm::vec3(-0.5f, -0.5f,  0.5f), color, glm::vec2(0.0f, 0.0f) },

        // Left Face
        { glm::vec3(-0.5f,  0.5f,  0.5f), color, glm::vec2(1.0f, 0.0f) },
        { glm::vec3(-0.5f,  0.5f, -0.5f), color, glm::vec2(1.0f, 1.0f) },
        { glm::vec3(-0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f) },
        { glm::vec3(-0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f) },
        { glm::vec3(-0.5f, -0.5f,  0.5f), color, glm::vec2(0.0f, 0.0f) },
        { glm::vec3(-0.5f,  0.5f,  0.5f), color, glm::vec2(1.0f, 0.0f) },

        // Right Face
        { glm::vec3( 0.5f,  0.5f,  0.5f), color, glm::vec2(1.0f, 0.0f) },
        { glm::vec3( 0.5f,  0.5f, -0.5f), color, glm::vec2(1.0f, 1.0f) },
        { glm::vec3( 0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f) },
        { glm::vec3( 0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f) },
        { glm::vec3( 0.5f, -0.5f,  0.5f), color, glm::vec2(0.0f, 0.0f) },
        { glm::vec3( 0.5f,  0.5f,  0.5f), color, glm::vec2(1.0f, 0.0f) },

        // Bottom Face
        { glm::vec3(-0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f) },
        { glm::vec3( 0.5f, -0.5f, -0.5f), color, glm::vec2(1.0f, 1.0f) },
        { glm::vec3( 0.5f, -0.5f,  0.5f), color, glm::vec2(1.0f, 0.0f) },
        { glm::vec3( 0.5f, -0.5f,  0.5f), color, glm::vec2(1.0f, 0.0f) },
        { glm::vec3(-0.5f, -0.5f,  0.5f), color, glm::vec2(0.0f, 0.0f) },
        { glm::vec3(-0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f) },

        // Top Face
        { glm::vec3(-0.5f,  0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f) },
        { glm::vec3( 0.5f,  0.5f, -0.5f), color, glm::vec2(1.0f, 1.0f) },
        { glm::vec3( 0.5f,  0.5f,  0.5f), color, glm::vec2(1.0f, 0.0f) },
        { glm::vec3( 0.5f,  0.5f,  0.5f), color, glm::vec2(1.0f, 0.0f) },
        { glm::vec3(-0.5f,  0.5f,  0.5f), color, glm::vec2(0.0f, 0.0f) },
        { glm::vec3(-0.5f,  0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f) }
    };
    mesh.indices = {

    };
    return mesh;
}

float Cube::getVolume() const{
    return (width*height*depth); 
}