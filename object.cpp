#include "object.h"

#include <iostream>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "renderer.h"
#include "glm/gtx/transform.hpp"
#include <exception>



bool Object::loadOBJ(const char *path, std::vector<glm::vec3> &out_vertices, std::vector<glm::vec2> &out_uvs, std::vector<glm::vec3> &out_normals)
{
    std::vector< unsigned int > vertexIndices, uvIndices, normalIndices;
    std::vector< glm::vec3 > temp_vertices;
    std::vector< glm::vec2 > temp_uvs;
    std::vector< glm::vec3 > temp_normals;

    FILE * file = fopen(path, "r");
    if( file == NULL ){
        printf("Impossible to open the file !\n");
        return false;
    }

    int shift = 0;

    while( 1 ){

        char lineHeader[128];
        // read the first word of the line
        int res = fscanf(file, "%s", lineHeader);
        if (res == EOF)
            break; // EOF = End Of File. Quit the loop.

        // else : parse lineHeader
        if ( strcmp( lineHeader, "v" ) == 0 ){
            glm::vec3 vertex;
            fscanf(file, "%f %f %f\n", &vertex.x, &vertex.y, &vertex.z );
            temp_vertices.push_back(vertex);
        }
        else if ( strcmp( lineHeader, "vt" ) == 0 ){
            glm::vec2 uv;
            fscanf(file, "%f %f\n", &uv.x, &uv.y );
            temp_uvs.push_back(uv);
        }
        else if ( strcmp( lineHeader, "vn" ) == 0 ){
            glm::vec3 normal;
            fscanf(file, "%f %f %f\n", &normal.x, &normal.y, &normal.z );
            temp_normals.push_back(normal);
        }
        else if ( strcmp( lineHeader, "f" ) == 0 ){


            unsigned int vertexIndex[5], uvIndex[5], normalIndex[5];
            int matches = fscanf(file, "%d/%d/%d %d/%d/%d %d/%d/%d %d/%d/%d %d/%d/%d\n", &vertexIndex[0], &uvIndex[0], &normalIndex[0], &vertexIndex[1], &uvIndex[1], &normalIndex[1], &vertexIndex[2], &uvIndex[2], &normalIndex[2], &vertexIndex[3], &uvIndex[3], &normalIndex[3], &vertexIndex[4], &uvIndex[4], &normalIndex[4] );

            if(matches%3==0){
                int nb_pts = matches/3;
                if (nb_pts == 3){
                    vertexIndices.push_back(vertexIndex[0]);
                    vertexIndices.push_back(vertexIndex[1]);
                    vertexIndices.push_back(vertexIndex[2]);
                    uvIndices.push_back(uvIndex[0]);
                    uvIndices.push_back(uvIndex[1]);
                    uvIndices.push_back(uvIndex[2]);
                    normalIndices.push_back(normalIndex[0]);
                    normalIndices.push_back(normalIndex[1]);
                    normalIndices.push_back(normalIndex[2]);
                }

                else if(nb_pts==4){
                    // std::cout<<"carré"<<std::endl;


                    vertexIndices.push_back(vertexIndex[0]);
                    vertexIndices.push_back(vertexIndex[1]);
                    vertexIndices.push_back(vertexIndex[2]);
                    uvIndices.push_back(uvIndex[0]);
                    uvIndices.push_back(uvIndex[1]);
                    uvIndices.push_back(uvIndex[2]);
                    normalIndices.push_back(normalIndex[0]);
                    normalIndices.push_back(normalIndex[1]);
                    normalIndices.push_back(normalIndex[2]);

                    vertexIndices.push_back(vertexIndex[0]);
                    vertexIndices.push_back(vertexIndex[2]);
                    vertexIndices.push_back(vertexIndex[3]);
                    uvIndices.push_back(uvIndex[0]);
                    uvIndices.push_back(uvIndex[2]);
                    uvIndices.push_back(uvIndex[3]);
                    normalIndices.push_back(normalIndex[0]);
                    normalIndices.push_back(normalIndex[2]);
                    normalIndices.push_back(normalIndex[3]);
                }
                /*
                else if(nb_pts==5){
                    vertexIndices.push_back(vertexIndex[0]);
                    vertexIndices.push_back(vertexIndex[1]);
                    vertexIndices.push_back(vertexIndex[2]);
                    uvIndices.push_back(uvIndex[0]);
                    uvIndices.push_back(uvIndex[1]);
                    uvIndices.push_back(uvIndex[2]);
                    normalIndices.push_back(normalIndex[0]);
                    normalIndices.push_back(normalIndex[1]);
                    normalIndices.push_back(normalIndex[2]);

                    vertexIndices.push_back(vertexIndex[0]);
                    vertexIndices.push_back(vertexIndex[2]);
                    vertexIndices.push_back(vertexIndex[3]);
                    uvIndices.push_back(uvIndex[0]);
                    uvIndices.push_back(uvIndex[3]);
                    uvIndices.push_back(uvIndex[2]);
                    normalIndices.push_back(normalIndex[0]);
                    normalIndices.push_back(normalIndex[3]);
                    normalIndices.push_back(normalIndex[2]);

                    vertexIndices.push_back(vertexIndex[0]);
                    vertexIndices.push_back(vertexIndex[3]);
                    vertexIndices.push_back(vertexIndex[4]);
                    uvIndices.push_back(uvIndex[0]);
                    uvIndices.push_back(uvIndex[3]);
                    uvIndices.push_back(uvIndex[4]);
                    normalIndices.push_back(normalIndex[0]);
                    normalIndices.push_back(normalIndex[3]);
                    normalIndices.push_back(normalIndex[4]);
                }*/
            }
            else{
                printf("File can't be read by our simple parser : ( Try exporting with other options\n");
                return false;
            }

        }
    }
    std::cout<<temp_vertices.size()<<std::endl;
    for( unsigned int i=0; i < vertexIndices.size(); i++ ){
        unsigned int vertexIndex = vertexIndices[i];
        glm::vec3 vertex = temp_vertices[ vertexIndex-1 ];
        out_vertices.push_back(vertex);
    }
    for( unsigned int i=0; i < uvIndices.size(); i++ ){
        unsigned int uvIndex = uvIndices[i];
        glm::vec2 uv = temp_uvs[ uvIndex-1 ];
        out_uvs.push_back(uv);
    }
    for( unsigned int i=0; i < normalIndices.size(); i++ ){
        unsigned int normalIndex = normalIndices[i];
        glm::vec3 normal = temp_normals[ normalIndex-1 ];
        out_normals.push_back(normal);
    }

    return true;
}


// Returns true iif v1 can be considered equal to v2
bool is_near(float v1, float v2){
    return v1 == v2;
}


// Searches through all already-exported vertices
// for a similar one.
// Similar = same position + same UVs + same normal
bool getSimilarVertexIndex(
    glm::vec3 & in_vertex,
    glm::vec2 & in_uv,
    glm::vec3 & in_normal,
    std::vector<glm::vec3> & out_vertices,
    std::vector<glm::vec2> & out_uvs,
    std::vector<glm::vec3> & out_normals,
    unsigned int & result
){
    // Lame linear search
    for ( unsigned int i=0; i<out_vertices.size(); i++ ){
        if (
            is_near( in_vertex.x , out_vertices[i].x ) &&
            is_near( in_vertex.y , out_vertices[i].y ) &&
            is_near( in_vertex.z , out_vertices[i].z ) &&
            is_near( in_uv.x     , out_uvs     [i].x ) &&
            is_near( in_uv.y     , out_uvs     [i].y ) &&
            is_near( in_normal.x , out_normals [i].x ) &&
            is_near( in_normal.y , out_normals [i].y ) &&
            is_near( in_normal.z , out_normals [i].z )
        ){
            result = i;
            return true;
        }
    }
    // No other vertex could be used instead.
    // Looks like we'll have to add it to the VBO.
    return false;
}



void indexVBO_slow(
    std::vector<glm::vec3> & in_vertices,
    std::vector<glm::vec2> & in_uvs,
    std::vector<glm::vec3> & in_normals,

    std::vector<unsigned int> & out_indices,
    std::vector<glm::vec3> & out_vertices,
    std::vector<glm::vec2> & out_uvs,
    std::vector<glm::vec3> & out_normals
){
    // For each input vertex
    for ( unsigned int i=0; i<in_vertices.size(); i++ ){

        // Try to find a similar vertex in out_XXXX
        unsigned int index;
        bool found = getSimilarVertexIndex(in_vertices[i], in_uvs[i], in_normals[i],     out_vertices, out_uvs, out_normals, index);

        if ( found ){ // A similar vertex is already in the VBO, use it instead !
            out_indices.push_back( index );
        }else{ // If not, it needs to be added in the output data.
            out_vertices.push_back( in_vertices[i]);
            out_uvs     .push_back( in_uvs[i]);
            out_normals .push_back( in_normals[i]);
            out_indices .push_back( (unsigned int)out_vertices.size() - 1 );
        }
    }
}



struct PackedVertex{
    glm::vec3 position;
    glm::vec2 uv;
    glm::vec3 normal;
    bool operator<(const PackedVertex that) const{
        std::cout<<"inf"<<std::endl;
        return memcmp((void*)this, (void*)&that, sizeof(PackedVertex))>0;
    };
};


bool getSimilarVertexIndex_fast(
    PackedVertex & packed,
    std::map<PackedVertex,unsigned int> & VertexToOutIndex,
    unsigned int & result
){
    std::map<PackedVertex,unsigned int>::iterator it = VertexToOutIndex.find(packed);
    if ( it == VertexToOutIndex.end() ){
        return false;
    }else{
        result = it->second;
        /*std::cout<<packed.position.x<<", "<<packed.position.y<<", "<<packed.position.z<<" -> "<<
                    it->first.position.x<<", "<<it->first.position.y<<" ,"<<it->first.position.z<<std::endl;*/
        return true;
    }
}



void indexVBO(
    std::vector<glm::vec3> & in_vertices,
    std::vector<glm::vec2> & in_uvs,
    std::vector<glm::vec3> & in_normals,

    std::vector<unsigned int> & out_indices,
    std::vector<glm::vec3> & out_vertices,
    std::vector<glm::vec2> & out_uvs,
    std::vector<glm::vec3> & out_normals
){
    std::map<PackedVertex,unsigned int> VertexToOutIndex;

    // For each input vertex
    for ( unsigned int i=0; i<in_vertices.size(); i++ ){

        PackedVertex packed = {in_vertices[i], in_uvs[i], in_normals[i]};


        // Try to find a similar vertex in out_XXXX
        unsigned int index;
        bool found = getSimilarVertexIndex_fast( packed, VertexToOutIndex, index);



        if ( found ){ // A similar vertex is already in the VBO, use it instead !
            out_indices.push_back( index );
            /*std::cout<<index<<" : "<<out_vertices[index].x<<", "<<out_vertices[index].y<<", "<<out_vertices[index].z
                    <<" -> "<<in_vertices[i].x<<", "<<in_vertices[i].y<<", "<<in_vertices[i].z<<std::endl;*/
        }else{ // If not, it needs to be added in the output data.
            out_vertices.push_back( in_vertices[i]);
            out_uvs     .push_back( in_uvs[i]);
            out_normals .push_back( in_normals[i]);
            unsigned int newindex = (unsigned int)(out_vertices.size() - 1);
            out_indices .push_back( newindex );
            VertexToOutIndex[ packed ] = newindex;
        }
        /*out_vertices.push_back( in_vertices[i]);
        out_uvs     .push_back( in_uvs[i]);
        out_normals .push_back( in_normals[i]);
        unsigned int newindex = (unsigned int)out_vertices.size() - 1;
        out_indices .push_back( newindex );
        VertexToOutIndex[ packed ] = newindex;*/
    }
}


Object::Object(std::vector<glm::vec3> vertices, std::vector<glm::vec2> uvs, std::vector<glm::vec3> normals, std::string texturePath):m_vb(0), m_uvsb(0), m_normalsb(0), m_ib(0), m_texture(0),
    position(0,0,0), rotationAngles(0,0,0)
{
     /*std::vector< glm::vec3 > indexedVertices;
     std::vector< glm::vec2 > indexedUvs;
     std::vector< glm::vec3 > indexedNormals;
     std::vector<unsigned int> indices;
     indexVBO(vertices, uvs, normals, indices, indexedVertices, indexedUvs, indexedNormals);

     m_vb = new VertexBuffer(indexedVertices);
     m_uvsb = new UVBuffer(indexedUvs);
     m_normalsb = new VertexBuffer(indexedNormals);
     m_ib = new IndexBuffer(&indices[0],indices.size());*/

    m_vb = new VertexBuffer(vertices);
    m_uvsb = new UVBuffer(uvs);
    m_normalsb = new VertexBuffer(normals);


     m_texture = new Texture(texturePath);

}

Object::Object(const std::string objPath, std::string texturePath):m_vb(0), m_uvsb(0), m_normalsb(0), m_ib(0), m_texture(0),
    position(0,0,0), rotationAngles(0,0,0)
{

    m_texture = new Texture(texturePath);

    std::vector<glm::vec3> vertices;
    std::vector<glm::vec2> uvs;
    std::vector<glm::vec3> normals;


    bool loaded = loadOBJ(objPath.c_str(), vertices, uvs, normals);

    if (!loaded){
        std::cout<<"Issue on obj loading"<<std::endl;
        throw std::exception();
    }

    /*std::vector< glm::vec3 > indexedVertices;
    std::vector< glm::vec2 > indexedUvs;
    std::vector< glm::vec3 > indexedNormals;
    std::vector<unsigned int> indices;
    indexVBO_slow(vertices, uvs, normals, indices, indexedVertices, indexedUvs, indexedNormals);

    std::cout<<vertices.size()<<" -> "<<indexedVertices.size()<<std::endl;
    std::cout<<indices.size()<<std::endl;
    m_vb = new VertexBuffer(indexedVertices);
    m_uvsb = new UVBuffer(indexedUvs);
    m_normalsb = new VertexBuffer(indexedNormals);
    m_ib = new IndexBuffer(&indices[0],indices.size());*/
    m_ib = 0;

    m_vb = new VertexBuffer(vertices);
    m_uvsb = new UVBuffer(uvs);
    m_normalsb = new VertexBuffer(normals);

}

Object::~Object()
{
    delete m_vb;
    if (m_uvsb) delete m_uvsb;
    if (m_normalsb) delete m_normalsb;
    if (m_ib) delete m_ib;
    if (m_texture) delete m_texture;
}

void Object::Bind() const
{
    m_vb->Bind(0);
    if (m_uvsb) m_uvsb->Bind(1);
    if (m_normalsb) m_normalsb->Bind(2);
    if (m_ib) m_ib->Bind();
    if (m_texture) m_texture->Bind(0);
}

void Object::Unbind() const
{
    m_vb->Unbind();
    if (m_uvsb) m_uvsb->Unbind();
    if (m_normalsb) m_normalsb->Unbind();
    if (m_ib) m_ib->Unbind();
    if (m_texture) m_texture->Unbind();
}



void Object::Draw() const
{
    if (m_ib) {
        GLCall(glDrawElements(GL_TRIANGLES,m_ib->GetCount(), GL_UNSIGNED_INT, nullptr));}
    else GLCall(glDrawArrays(GL_TRIANGLES,0, m_vb->getSize()));
}

glm::mat4 Object::getModelMatrix()
{
    glm::mat4 m = glm::translate(glm::mat4(1), position);

    m=glm::rotate(m, rotationAngles.y, glm::vec3(0,1,0));
    m=glm::rotate(m, rotationAngles.x, glm::vec3(1,0,0));
    m=glm::rotate(m, rotationAngles.z, glm::vec3(0,0,1));
    m=glm::scale(m, glm::vec3(scale));
    return m;
}
