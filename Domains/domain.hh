#ifndef __DOMAIN__HH__
#define __DOMAIN__HH__

/* -------------------------------------------------------------------------- */

/**
  * Documentation TODO  domain is supposed to be given a whatever thing and then divide them 
  * into "rectangles", and then for each rectangle to create a Grid. 
  * 
  * The grid constructor takes for each coordinate its minimal and maximal value and the 
  * number of points for each axis 
  */

template <std::size_t T>
class Domain{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
// we're missing constructor and destructors


  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:

  //!Documentation TODO
  std::vector<Grid<T>> mDomain;
  //!Documentation TODO
  int mNumOfGrids;

};

/* -------------------------------------------------------------------------- */
#endif //__DOMAIN__HH__
