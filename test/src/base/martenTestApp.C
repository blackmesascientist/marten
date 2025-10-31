//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html
#include "martenTestApp.h"
#include "martenApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "MooseSyntax.h"

InputParameters
martenTestApp::validParams()
{
  InputParameters params = martenApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

martenTestApp::martenTestApp(const InputParameters & parameters) : MooseApp(parameters)
{
  martenTestApp::registerAll(
      _factory, _action_factory, _syntax, getParam<bool>("allow_test_objects"));
}

martenTestApp::~martenTestApp() {}

void
martenTestApp::registerAll(Factory & f, ActionFactory & af, Syntax & s, bool use_test_objs)
{
  martenApp::registerAll(f, af, s);
  if (use_test_objs)
  {
    Registry::registerObjectsTo(f, {"martenTestApp"});
    Registry::registerActionsTo(af, {"martenTestApp"});
  }
}

void
martenTestApp::registerApps()
{
  registerApp(martenApp);
  registerApp(martenTestApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
// External entry point for dynamic application loading
extern "C" void
martenTestApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  martenTestApp::registerAll(f, af, s);
}
extern "C" void
martenTestApp__registerApps()
{
  martenTestApp::registerApps();
}
