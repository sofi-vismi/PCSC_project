#ifndef __DOMAIN__HH__
#define __DOMAIN__HH__

/* -------------------------------------------------------------------------- */

/**
  * Domain is supposed to be given a whatever thing and then divide them 
  * into "rectangles", and then for each rectangle to create a Grid. It is the one 
  * who calls the grid constructor.
  * 
  * The grid constructor takes for each axis its minimal and maximal value and the 
  * number of points for each axis 
  */

template <std::size_t T>
class Domain{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
// we're missing constructor and destructors

  Domain();

  std::size_t GetNumOfGrids() const {
      return mDomain.size();
  };
  
  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:

  //!Documentation TODO
  std::vector<Grid<T>> mDomain;

};

/* -------------------------------------------------------------------------- */
#endif //__DOMAIN__HH__
