#include "martenApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "ModulesApp.h"
#include "MooseSyntax.h"

InputParameters
martenApp::validParams()
{
  InputParameters params = MooseApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

martenApp::martenApp(const InputParameters & parameters) : MooseApp(parameters)
{
  martenApp::registerAll(_factory, _action_factory, _syntax);
}

martenApp::~martenApp() {}

void
martenApp::registerAll(Factory & f, ActionFactory & af, Syntax & syntax)
{
  ModulesApp::registerAllObjects<martenApp>(f, af, syntax);
  Registry::registerObjectsTo(f, {"martenApp"});
  Registry::registerActionsTo(af, {"martenApp"});

  /* register custom execute flags, action syntax, etc. here */
}

void
martenApp::registerApps()
{
  registerApp(martenApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
extern "C" void
martenApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  martenApp::registerAll(f, af, s);
}
extern "C" void
martenApp__registerApps()
{
  martenApp::registerApps();
}
