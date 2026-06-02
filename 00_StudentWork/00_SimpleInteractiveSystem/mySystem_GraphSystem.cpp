//********************************************
// Student Name			:黃崇軒
// Student ID			:114550051
// Student Email Address:huangch.cs14@nycu.edu.tw
//********************************************
//
//
// Instructor: Sai-Keung WONG
// Email:	cswingo@cs.nctu.edu.tw
//			wingo.wong@gmail.com
//
// National Yang Ming Chiao Tung University, Taiwan
// Computer Science
// Date: 2026/02
//
//
#include <iostream>
#include "mySystem_GraphSystem.h"
#include <time.h>
#include <cmath>
#include <algorithm>

using namespace std;

namespace SYS_CONSTANTS {
     int max_int = INT_MAX;
     double max_double = DBL_MAX;
};

int Param::GRAPH_MAX_NUM_NODES = 10000;
int Param::GRAPH_MAX_NUM_EDGES = 10000;

GRAPH_SYSTEM::GRAPH_SYSTEM( )
{
    mFlgAutoNodeDeletion = false;
    mFlgShowNodeDepth = false;

    mOperation = GRAPH_OPERATION::GRAPH_OPERATION_SHORTEST_PATH;
    mOperationName = "SHORTEST_PATH";

    mMaxNodeDepth = 0.0;

    mStartNode = nullptr;
    mDestinationNode = nullptr;

    initMemoryPool();
    createDefaultGraph();
}

void GRAPH_SYSTEM::initMemoryPool( )
{
    mMaxNumNodes = Param::GRAPH_MAX_NUM_NODES;
    mMaxNumEdges = Param::GRAPH_MAX_NUM_EDGES;

    mNodeArr_Pool = new GRAPH_NODE[mMaxNumNodes];
    mEdgeArr_Pool = new GRAPH_EDGE[mMaxNumEdges];

    mCurNumOfActiveNodes = 0;
    mCurNumOfActiveEdges = 0;
    mActiveNodeArr = new int[mMaxNumNodes];
    mActiveEdgeArr = new int[mMaxNumEdges];

    mFreeNodeArr = new int[mMaxNumNodes];
    mFreeEdgeArr = new int[mMaxNumEdges];
    //
    for ( int i = 0; i < mMaxNumNodes; ++i ) {
        mNodeArr_Pool[ i ].id = i;
    }
    for ( int i = 0; i < mMaxNumEdges; ++i ) {
        mEdgeArr_Pool[ i ].id = i;
    }
    reset( );
}

void GRAPH_SYSTEM::reset( )
{
    stopAutoNodeDeletion();

    mCurNumOfActiveNodes = 0;
    mCurNumOfActiveEdges = 0;

    mCurNumOfFreeNodes = mMaxNumNodes;
    mCurNumOfFreeEdges = mMaxNumEdges;

    for ( int i = 0; i < mCurNumOfFreeNodes; ++i ) {
        mFreeNodeArr[ i ] = i;
    }
    for ( int i = 0; i < mCurNumOfFreeEdges; ++i ) {
        mFreeEdgeArr[ i ] = i;
    }

    mPassiveSelectedNode = 0;
    mSelectedNode = 0;
    
    mFlgAutoNodeDeletion = false;
    mFlgShowNodeDepth = false;
    mMaxNodeDepth = 0.0;

    mStartNode = nullptr;
    mDestinationNode = nullptr;
}

GRAPH_NODE *GRAPH_SYSTEM::getFreeNode( ) 
{
    if ( mCurNumOfFreeNodes == 0 ) return 0;
    --mCurNumOfFreeNodes;
    int id = mFreeNodeArr[ mCurNumOfFreeNodes ];
    GRAPH_NODE *n = &mNodeArr_Pool[ id ];
    mActiveNodeArr[ mCurNumOfActiveNodes ] = id;
    n->dynamicID = mCurNumOfActiveNodes;
    ++mCurNumOfActiveNodes;
    return n;
}

GRAPH_EDGE *GRAPH_SYSTEM::getFreeEdge( )
{
    if ( mCurNumOfFreeEdges == 0 ) return 0;
    --mCurNumOfFreeEdges;
    int id = mFreeEdgeArr[ mCurNumOfFreeEdges ];
    GRAPH_EDGE *e = &mEdgeArr_Pool[ id ];
    mActiveEdgeArr[ mCurNumOfActiveEdges ] = id;
    e->dynamicID = mCurNumOfActiveEdges;

    ++mCurNumOfActiveEdges;
    return e;
}

void GRAPH_SYSTEM::createDefaultGraph( )
{
    cout << "here"<< endl;
    reset( );

    float offset_x = 90.;
    float offset_z = 15.;

    int n_0 = addNode(offset_x + 0.0, 0.0, offset_z + 0.0 );
    cout << "n_0:"<< n_0 << endl;

    // modify and add your code heres
    int n_1 = addNode(offset_x + 15.0, 0.0, offset_z + 0.0);
    int n_2 = addNode(offset_x + 0.0, 0.0, offset_z + 15.0);
    addEdge( n_0, n_1 );
    addEdge( n_1, n_2 );
}

void GRAPH_SYSTEM::createRandomGraph_DoubleCircles(int n)
{
    reset( );

    float dx = 5.0;
    float dz = 5.0;
    float r = 15; // radius
    float d = 10; // layer distance
    float offset_x = 90.;
    float offset_z = 15.;
    
    // modify and add your code heres
    vector<int> inner_nodes(n);
    vector<int> outer_nodes(n);

    for (int i = 0; i < n; ++i) {
        float angle = i * (2.0 * 3.14159265 / n);
        inner_nodes[i] = addNode(offset_x + r * cos(angle), 0.0, offset_z + r * sin(angle), 1.0);
        outer_nodes[i] = addNode(offset_x + (r + d) * cos(angle), 0.0, offset_z + (r + d) * sin(angle), 1.0);
    }

    for (int i = 0; i < n; ++i) {
        addEdge(inner_nodes[i], inner_nodes[(i + 1) % n]);
        addEdge(outer_nodes[i], outer_nodes[(i + 1) % n]);
        // Randomly connect inner to outer
        if (rand() % 2 == 0) {
            addEdge(inner_nodes[i], outer_nodes[i]);
        }
    }
}

void GRAPH_SYSTEM::createNet_Circular( int n, int num_layers )
{
    reset( );

    float dx = 5.0;
    float dz = 5.0;
    float r = 5; // radius
    float d = 5; // layer distance 
    float offset_x = 90.;
    float offset_z = 30.;

    // modify and add your code heres
    vector<int> nodes(n * num_layers);

    for (int i = 0; i < num_layers; ++i) {
        float cur_r = r + i * d;
        for (int j = 0; j < n; ++j) {
            float angle = j * (2.0 * 3.14159265 / n);
            nodes[i * n + j] = addNode(offset_x + cur_r * cos(angle), 0.0, offset_z + cur_r * sin(angle), 1.0);
        }
    }

    for (int i = 0; i < num_layers; ++i) {
        for (int j = 0; j < n; ++j) {
            addEdge(nodes[i * n + j], nodes[i * n + (j + 1) % n]);
            if (i < num_layers - 1) {
                addEdge(nodes[i * n + j], nodes[(i + 1) * n + j]);
            }
        }
    }
}

void GRAPH_SYSTEM::createNet_Square( int n, int num_layers )
{
    reset( );

    float dx = 5.0;
    float dz = 5.0;
    float r = 5; // radius
    float d = 5; // layer distance 
    float offset_x = 5.;
    float offset_z = 5.;
    
    // modify and add your code heres
    vector<int> nodes(n * num_layers);
    for (int i = 0; i < num_layers; ++i) {
        for (int j = 0; j < n; ++j) {
            nodes[i * n + j] = addNode(offset_x + j * dx, 0.0, offset_z + i * dz, 1.0);
        }
    }

    for (int i = 0; i < num_layers; ++i) {
        for (int j = 0; j < n; ++j) {
            if (j < n - 1) addEdge(nodes[i * n + j], nodes[i * n + j + 1]);
            if (i < num_layers - 1) addEdge(nodes[i * n + j], nodes[(i + 1) * n + j]);
        }
    }
}

void GRAPH_SYSTEM::createNet_RadicalCircular( int n ) {

    reset( );

    float offset_x = 90.0;
    float offset_z = 15.0;

    float r = 15; // radius

    // modify and add your code heres
    int centerNode = addNode(offset_x, 0.0, offset_z, 1.0);
    vector<int> nodes(n);

    for (int i = 0; i < n; ++i) {
        float angle = i * (2.0 * 3.14159265 / n);
        nodes[i] = addNode(offset_x + r * cos(angle), 0.0, offset_z + r * sin(angle), 1.0);
    }

    for (int i = 0; i < n; ++i) {
        addEdge(nodes[i], nodes[(i + 1) % n]);
        addEdge(centerNode, nodes[i]);
    }
}

int GRAPH_SYSTEM::addNode( float x, float y, float z, float r )
{
    // modify and add your code heres
    GRAPH_NODE *g = getFreeNode();
    if (g == nullptr) return -1;
    
    g->p.x = x;
    g->p.y = y;
    g->p.z = z;
    g->r = r;
    g->edgeID.clear();
    
    return g->id;
}

int GRAPH_SYSTEM::addEdge( int nodeID_0, int nodeID_1 )
{
    // modify and add your code heres
    if (nodeID_0 == nodeID_1) return -1;
    GRAPH_EDGE *e = getFreeEdge();
    if (e == nullptr) return -1;

    e->nodeID[0] = nodeID_0;
    e->nodeID[1] = nodeID_1;

    mNodeArr_Pool[nodeID_0].edgeID.push_back(e->id);
    mNodeArr_Pool[nodeID_1].edgeID.push_back(e->id);

    return e->id;
}

void GRAPH_SYSTEM::askForInput( )
{
    // modify and add your code heres
    cout << "GRAPH_SYSTEM" << endl;
    cout << "Key usage:" << endl;
    cout << "1: create a default graph" << endl;
    cout << "2: create a Net_Circular graph" << endl;
    cout << "3: create a Net_Square graph" << endl;
    cout << "4: create a Net_RadicalCircular graph" << endl;
    cout << "5: create a RandomGraph_DoubleCircles graph" << endl;
    cout << "Delete: delete a selected node and all the edges incident to it" << endl;
    cout << "Spacebar: Change operation" << endl;
    cout << " " << endl;
    cout << "Use the mouse to select nodes and add edges" << endl;
    cout << "Click the left button to select/unselect or create an edge" << endl;
    cout << " " << endl;
    cout << "A selected node is highlighted as red." << endl;
}

GRAPH_NODE *GRAPH_SYSTEM::findNearestNode( double x, double z, double &cur_distance2 ) const
{
    GRAPH_NODE *n = nullptr;
    // modify and add your code heres
    cur_distance2 = SYS_CONSTANTS::max_double;
    for (int i = 0; i < mCurNumOfActiveNodes; ++i) {
        GRAPH_NODE *curr = &mNodeArr_Pool[mActiveNodeArr[i]];
        double dx = curr->p.x - x;
        double dz = curr->p.z - z;
        double d2 = dx * dx + dz * dz;

        if (d2 < cur_distance2) {
            cur_distance2 = d2;
            n = curr;
        }
    }
    return n;
}

void GRAPH_SYSTEM::moveTo(double x, double y )
{
    if (!mSelectedNode) return;
    mSelectedNode->p.x = x;
    mSelectedNode->p.z = y;
}

void GRAPH_SYSTEM::clickAt(double x, double z)
{
    double cur_d2;
    GRAPH_NODE *nearest_node = findNearestNode( x, z, cur_d2 );
    if (nearest_node == 0 ) {
        mSelectedNode = 0;
        return;
    }
    if ( cur_d2 > nearest_node->r* nearest_node->r ) {
        mSelectedNode = 0;
        return;
    }
    if ( mSelectedNode == nearest_node) {
        mSelectedNode = 0;
        return;
    }

    performOperation(nearest_node);
}

void GRAPH_SYSTEM::performOperation(GRAPH_NODE* node) {
    switch (mOperation) {
    case GRAPH_OPERATION::GRAPH_OPERATION_NODE_DEPTH:
        mSelectedNode = node;
        mFlgShowNodeDepth = true;
        computeDepthOfAllNodesFromSelectedNode();
        break;
    case GRAPH_OPERATION::GRAPH_OPERATION_ADD_EDGE:
        if (mSelectedNode != 0) {
            addEdge(mSelectedNode->id, node->id);
            mSelectedNode = 0;
            return;
        }
        mSelectedNode = node;
        break;
    case GRAPH_OPERATION::GRAPH_OPERATION_SHORTEST_PATH:
        if (mSelectedNode != 0) {
            mStartNode = mSelectedNode;
            mDestinationNode = node;
            computeShortestPath();
            mSelectedNode = 0;
            return;
        }
        mSelectedNode = node;
        break;
    }
}

void GRAPH_SYSTEM::deleteEdge( int edgeID )
{
    // modify and add your code heres
    GRAPH_EDGE *e = &mEdgeArr_Pool[edgeID];
    int dynamicID = e->dynamicID;

    // Remove the edge from the edge list of both nodes
    removeEdgeFromNode(e, e->nodeID[0]);
    removeEdgeFromNode(e, e->nodeID[1]);

    // Swap the deleted edge with the last active edge to maintain O(1) Active Array
    int lastActiveEdgeID = mActiveEdgeArr[mCurNumOfActiveEdges - 1];
    
    mActiveEdgeArr[dynamicID] = lastActiveEdgeID;
    mEdgeArr_Pool[lastActiveEdgeID].dynamicID = dynamicID;

    mCurNumOfActiveEdges--;

    // Put the deleted edge ID back to Free Array
    mFreeEdgeArr[mCurNumOfFreeEdges] = edgeID;
    mCurNumOfFreeEdges++;
}

void GRAPH_SYSTEM::removeEdgeFromNode( const GRAPH_EDGE *e, int nodeID )
{
    // modify and add your code heres
    GRAPH_NODE *n = &mNodeArr_Pool[nodeID];
    for (size_t i = 0; i < n->edgeID.size(); ++i) {
        if (n->edgeID[i] == e->id) {
            n->edgeID[i] = n->edgeID.back();
            n->edgeID.pop_back();
            break;
        }
    }
}

void GRAPH_SYSTEM::deleteEdgesOfNode( int nodeID )
{
    // modify and add your code heres
    GRAPH_NODE *n = &mNodeArr_Pool[nodeID];
    while (!n->edgeID.empty()) {
        deleteEdge(n->edgeID.back());
    }
}

void GRAPH_SYSTEM::deleteNode( int nodeID ) {
    // modify and add your code heres
    if (mCurNumOfActiveNodes <= 0) return;
    GRAPH_NODE *n = &mNodeArr_Pool[nodeID];
    
    // 1. Delete all edges connected to this node
    deleteEdgesOfNode(nodeID);

    // 2. Swap the deleted node with the last active node to maintain O(1) Active Array
    int dynamicID = n->dynamicID;
    int lastActiveNodeID = mActiveNodeArr[mCurNumOfActiveNodes - 1];

    mActiveNodeArr[dynamicID] = lastActiveNodeID;
    mNodeArr_Pool[lastActiveNodeID].dynamicID = dynamicID;

    mCurNumOfActiveNodes--;
    
    // 3. Put the deleted node ID back to Free Array
    mFreeNodeArr[mCurNumOfFreeNodes] = nodeID;
    mCurNumOfFreeNodes++;
}

void GRAPH_SYSTEM::deleteSelectedNode(  ) {
    if ( mSelectedNode == 0 ) return;
    // modify and add your code heres
    deleteNode(mSelectedNode->id);
    mSelectedNode = 0;
}

bool GRAPH_SYSTEM::isSelectedNode( ) const
{
    return mSelectedNode != 0;
}

void GRAPH_SYSTEM::getInfoOfSelectedPoint( double &r, vector3 &p ) const
{
    if ( isSelectedNode( ) == false ) return;
    r = mSelectedNode->r;
    p = mSelectedNode->p;
}

void GRAPH_SYSTEM::changeOperation()
{
    switch (mOperation) {
    case GRAPH_OPERATION::GRAPH_OPERATION_NODE_DEPTH:
        mOperation = GRAPH_OPERATION::GRAPH_OPERATION_ADD_EDGE;
        mOperationName = "ADD_EDGE";
        break;
    case GRAPH_OPERATION::GRAPH_OPERATION_ADD_EDGE:
        mOperation = GRAPH_OPERATION::GRAPH_OPERATION_SHORTEST_PATH;
        mOperationName = "SHORTEST_PATH";
        break;
    case GRAPH_OPERATION::GRAPH_OPERATION_SHORTEST_PATH:
        mOperation = GRAPH_OPERATION::GRAPH_OPERATION_NODE_DEPTH;
        mOperationName = "NODE_DEPTH";
        break;
    }
}

void GRAPH_SYSTEM::resetDepthOfAllNodes()
{
    mMaxNodeDepth = 0;
    // modify and add your code heres
    int numNodes = getNumOfNodes();
    for (int i = 0; i < numNodes; ++i) {
        int nodeID = mActiveNodeArr[i];
        GRAPH_NODE* n = &mNodeArr_Pool[nodeID];
        n->depth = SYS_CONSTANTS::max_int;
        n->visited = false;
    }
}

void GRAPH_SYSTEM::computeDepthOfAllNodesFromSelectedNode(GRAPH_NODE* node, int depth)
{
    if (node == 0) return;
    node->depth = depth;
    node->visited = true;
    
    // modify and add your code heres
    for (int i = 0; i < node->edgeID.size(); ++i) {
        int edgeID = node->edgeID[i];
        GRAPH_EDGE *e = &mEdgeArr_Pool[edgeID];
        
        GRAPH_NODE *n0 = &mNodeArr_Pool[e->nodeID[0]];
        GRAPH_NODE *n1 = &mNodeArr_Pool[e->nodeID[1]];
        
        GRAPH_NODE *next = (n0 == node) ? n1 : n0;
        
        if (next->depth > depth + 1) {
            computeDepthOfAllNodesFromSelectedNode(next, depth + 1);
        }
    }
}

void GRAPH_SYSTEM::computeDepthOfAllNodesFromSelectedNode()
{
    // modify and add your code heres
    resetDepthOfAllNodes();
    if (mSelectedNode == nullptr) return;

    mMaxNodeDepth = 0;
    computeDepthOfAllNodesFromSelectedNode(mSelectedNode, 0);

    // Determine the mMaxNodeDepth
    int numNodes = getNumOfNodes();
    for (int i = 0; i < numNodes; ++i) {
        int nodeID = mActiveNodeArr[i];
        GRAPH_NODE* n = &mNodeArr_Pool[nodeID];
        if (n->depth != SYS_CONSTANTS::max_int && n->depth > mMaxNodeDepth) {
            mMaxNodeDepth = n->depth;
        }
    }
}

float GRAPH_SYSTEM::getNodeDepthFromSelectedNode(int nodeIndex) const
{
    float d = 0.0;
    // modify and add your code heres
    int nodeID = mActiveNodeArr[nodeIndex];
    d = mNodeArr_Pool[nodeID].depth;
    return d;
}

void GRAPH_SYSTEM::resetPathInformationOfAllNodes()
{
    // modify and add your code heres
    int numNodes = getNumOfNodes();
    for (int i = 0; i < numNodes; ++i) {
        int nodeID = mActiveNodeArr[i];
        GRAPH_NODE* n = &mNodeArr_Pool[nodeID];
        n->path_cost = SYS_CONSTANTS::max_double;
        n->path_parent = nullptr;
    }
}

void GRAPH_SYSTEM::computeShortestPath(GRAPH_NODE *node)
{
    if (node == 0) return;
    // modify and add your code heres
    for (int i = 0; i < node->edgeID.size(); ++i) {
        int edgeID = node->edgeID[i];
        GRAPH_EDGE* e = &mEdgeArr_Pool[edgeID];

        GRAPH_NODE* n0 = &mNodeArr_Pool[e->nodeID[0]];
        GRAPH_NODE* n1 = &mNodeArr_Pool[e->nodeID[1]];
        
        GRAPH_NODE* next = (n0 == node) ? n1 : n0;
        
        double d = node->p.distance(next->p);
        
        if (node->path_cost + d < next->path_cost) {
            next->path_cost = node->path_cost + d;
            next->path_parent = node;
            computeShortestPath(next);
        }
    }
}

void GRAPH_SYSTEM::computeShortestPath()
{
    // modify and add your code heres
    resetPathInformationOfAllNodes();
    if (mStartNode == nullptr || mDestinationNode == nullptr) return;

    mStartNode->path_cost = 0.0;
    computeShortestPath(mStartNode);
}

void GRAPH_SYSTEM::handleKeyPressedEvent( unsigned char key )
{
    switch( key ) {
    case 127: // delete
        mFlgAutoNodeDeletion = false;
        deleteSelectedNode( );
        break;
    case '1':
        mFlgAutoNodeDeletion = false;
        createDefaultGraph( );
        mSelectedNode = 0;
        break;
    case '2':
        mFlgAutoNodeDeletion = false;
        createNet_Circular(12, 6);
        mSelectedNode = 0;
        break;
    case '3':
        mFlgAutoNodeDeletion = false;
        createNet_Square(15, 4);
        mSelectedNode = 0;
        break;
    case '4':
        mFlgAutoNodeDeletion = false;
        createNet_RadicalCircular(24);
        mSelectedNode = 0;
        break;
    case '5':
        mNumPoints_DoubleCircles = 24;
        mFlgAutoNodeDeletion = false;
        createRandomGraph_DoubleCircles(mNumPoints_DoubleCircles);
        mSelectedNode = 0;
        break;
    case '<':
        mNumPoints_DoubleCircles--;
        if (mNumPoints_DoubleCircles<3) 
            mNumPoints_DoubleCircles = 3;
        mFlgAutoNodeDeletion = false;
        createRandomGraph_DoubleCircles(mNumPoints_DoubleCircles);
        mSelectedNode = 0;
        break;
    case '>':
        mNumPoints_DoubleCircles++;
        if (mNumPoints_DoubleCircles> 36) 
            mNumPoints_DoubleCircles = 36;
        mFlgAutoNodeDeletion = false;
        createRandomGraph_DoubleCircles(mNumPoints_DoubleCircles);
        mSelectedNode = 0;
        break;
    case 'r':
        mFlgAutoNodeDeletion = false;
        mSelectedNode = 0;
        break;
    case ' ':
        changeOperation();
        break;
    case 'd':
    case 'D':
        mFlgAutoNodeDeletion = !mFlgAutoNodeDeletion;
        break;
    }
}

void GRAPH_SYSTEM::handlePassiveMouseEvent( double x, double z )
{
    double cur_d2;
    GRAPH_NODE *n = findNearestNode( x, z, cur_d2 );
    if ( n == 0 ) return;
    if ( cur_d2 > n->r*n->r ) {
        mPassiveSelectedNode = 0;
        return;
    }
    mPassiveSelectedNode = n;
}

int GRAPH_SYSTEM::getNumOfNodes( ) const
{
    return mCurNumOfActiveNodes;
}

void GRAPH_SYSTEM::getNodeInfo( int nodeIndex, double &r, vector3 &p ) const
{
    int nodeID = mActiveNodeArr[ nodeIndex ];
    GRAPH_NODE *n = &mNodeArr_Pool[ nodeID ];
    r = n->r;
    p = n->p;
}

void GRAPH_SYSTEM::getNodeInfo(int nodeIndex, double& r, vector3& p, float& depth) const
{
    int nodeID = mActiveNodeArr[nodeIndex];
    GRAPH_NODE* n = &mNodeArr_Pool[nodeID];
    r = n->r;
    p = n->p;
    depth = n->depth;
}

int GRAPH_SYSTEM::getNumOfEdges( ) const
{
    return mCurNumOfActiveEdges;
}

vector3 GRAPH_SYSTEM::getNodePositionOfEdge( int edgeIndex, int nodeIndex ) const
{
    int edgeID = mActiveEdgeArr[ edgeIndex ];
    GRAPH_EDGE *e = &mEdgeArr_Pool[ edgeID ];
    return mNodeArr_Pool[ e->nodeID[ nodeIndex ] ].p;
}

void GRAPH_SYSTEM::stopAutoNodeDeletion()
{
    mFlgAutoNodeDeletion = false;
}

void GRAPH_SYSTEM::update( )
{
    if (!mFlgAutoNodeDeletion) {
        return;
    }
    if (mCurNumOfActiveNodes<=0) {
        mFlgAutoNodeDeletion = false;
        return;
    }
    Sleep(250);

    // modify and add your code
    if (mSelectedNode != nullptr) {
        deleteSelectedNode();
    } else {
        int nodeIndex = rand() % mCurNumOfActiveNodes;
        int nodeID = mActiveNodeArr[nodeIndex];
        deleteNode(nodeID);
    }

    mSelectedNode = 0;
    mPassiveSelectedNode = 0;
}
