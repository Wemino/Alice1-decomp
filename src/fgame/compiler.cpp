#include "g_local.h"
#include "compiler.h"

def_t def_ret;

def_t junkdef;

opcode_t pr_opcodes[] = {
	{ "<DONE>", "DONE", -1, false, &def_entity, &def_entity, &def_void },
	{ "++", "UINC_F", 1, true, &def_float, &def_void, &def_void },
	{ "--", "UDEC_F", 1, true, &def_float, &def_void, &def_void },
	{ "*", "MUL_F", 3, false, &def_float, &def_float, &def_float },
	{ "*", "MUL_V", 3, false, &def_vector, &def_vector, &def_float },
	{ "*", "MUL_FV", 3, false, &def_float, &def_vector, &def_vector },
	{ "*", "MUL_VF", 3, false, &def_vector, &def_float, &def_vector },
	{ "/", "DIV", 3, false, &def_float, &def_float, &def_float },
	{ "+", "ADD_F", 4, false, &def_float, &def_float, &def_float },
	{ "+", "ADD_V", 4, false, &def_vector, &def_vector, &def_vector },
	{ "+", "ADD_S", 4, false, &def_string, &def_string, &def_string },
	{ "+", "ADD_FS", 4, false, &def_float, &def_string, &def_string },
	{ "+", "ADD_SF", 4, false, &def_string, &def_float, &def_string },
	{ "-", "SUB_F", 4, false, &def_float, &def_float, &def_float },
	{ "-", "SUB_V", 4, false, &def_vector, &def_vector, &def_vector },
	{ "==", "EQ_F", 5, false, &def_float, &def_float, &def_float },
	{ "==", "EQ_V", 5, false, &def_vector, &def_vector, &def_float },
	{ "==", "EQ_S", 5, false, &def_string, &def_string, &def_float },
	{ "==", "EQ_E", 5, false, &def_entity, &def_entity, &def_float },
	{ "==", "EQ_FNC", 5, false, &def_function, &def_function, &def_float },
	{ "!=", "NE_F", 5, false, &def_float, &def_float, &def_float },
	{ "!=", "NE_V", 5, false, &def_vector, &def_vector, &def_float },
	{ "!=", "NE_S", 5, false, &def_string, &def_string, &def_float },
	{ "!=", "NE_E", 5, false, &def_entity, &def_entity, &def_float },
	{ "!=", "NE_FNC", 5, false, &def_function, &def_function, &def_float },
	{ "<=", "LE", 5, false, &def_float, &def_float, &def_float },
	{ ">=", "GE", 5, false, &def_float, &def_float, &def_float },
	{ "<", "LT", 5, false, &def_float, &def_float, &def_float },
	{ ">", "GT", 5, false, &def_float, &def_float, &def_float },
	{ "=", "STORE_F", 6, true, &def_float, &def_float, &def_float },
	{ "=", "STORE_V", 6, true, &def_vector, &def_vector, &def_vector },
	{ "=", "STORE_S", 6, true, &def_string, &def_string, &def_string },
	{ "=", "STORE_ENT", 6, true, &def_entity, &def_entity, &def_entity },
	{ "=", "STORE_FNC", 6, true, &def_function, &def_function, &def_function },
	{ "=", "STORE_FTOS", 6, true, &def_string, &def_float, &def_string },
	{ "*=", "UMUL_F", 6, true, &def_float, &def_float, &def_void },
	{ "/=", "UDIV_F", 6, true, &def_float, &def_float, &def_void },
	{ "+=", "UADD_F", 6, true, &def_float, &def_float, &def_void },
	{ "-=", "USUB_F", 6, true, &def_float, &def_float, &def_void },
	{ "&=", "UAND_F", 6, true, &def_float, &def_float, &def_void },
	{ "|=", "UOR_F", 6, true, &def_float, &def_float, &def_void },
	{ "<RETURN>", "RETURN", -1, false, &def_void, &def_void, &def_void },
	{ "!", "NOT_F", -1, false, &def_float, &def_void, &def_float },
	{ "!", "NOT_V", -1, false, &def_vector, &def_void, &def_float },
	{ "!", "NOT_S", -1, false, &def_vector, &def_void, &def_float },
	{ "!", "NOT_ENT", -1, false, &def_entity, &def_void, &def_float },
	{ "!", "NOT_FNC", -1, false, &def_function, &def_void, &def_float },
	{ "<IF>", "IF", -1, false, &def_float, &def_float, &def_void },
	{ "<IFNOT>", "IFNOT", -1, false, &def_float, &def_float, &def_void },
	{ "<CALL>", "CALL", -1, false, &def_function, &def_void, &def_void },
	{ "<OCALL>", "OCALL", -1, false, &def_function, &def_entity, &def_void },
	{ "<THREAD>", "THREAD", -1, false, &def_function, &def_void, &def_void },
	{ "<PUSH_F>", "PUSH_F", -1, false, &def_float, &def_void, &def_void },
	{ "<PUSH_V>", "PUSH_V", -1, false, &def_vector, &def_void, &def_void },
	{ "<PUSH_S>", "PUSH_S", -1, false, &def_string, &def_void, &def_void },
	{ "<PUSH_ENT>", "PUSH_ENT", -1, false, &def_entity, &def_void, &def_void },
	{ "<PUSH_FNC>", "PUSH_FNC", -1, false, &def_function, &def_void, &def_void },
	{ "<PUSH_FTOS>", "PUSH_FTOS", -1, false, &def_string, &def_void, &def_void },
	{ "<GOTO>", "GOTO", -1, false, &def_float, &def_void, &def_void },
	{ "&&", "AND", 7, false, &def_float, &def_float, &def_float },
	{ "||", "OR", 7, false, &def_float, &def_float, &def_float },
	{ "&", "BITAND", 3, false, &def_float, &def_float, &def_float },
	{ "|", "BITOR", 3, false, &def_float, &def_float, &def_float },
	{ NULL }
};

Compiler::Compiler( Program &prg ) : program( &prg ), lexer( prg ) {
}

def_t *Compiler::Statement( opcode_t *op, def_t *var_a, def_t *var_b ) {
	dstatement_t *statement;
	def_t        *var_c;
	eval_t        val;
	int           linenum;

	if ( program->numstatements >= MAX_STATEMENTS ) {
		lexer.ParseError( "Exceeded max statements." );
	}

	statement = &program->statements[program->numstatements];
	linenum = lexer.GetLineNumber();
	statement->linenumber = linenum;
	statement->fileIndex = lexer.fileIndex;
	program->numstatements++;

	statement->op = op - pr_opcodes;
	statement->a = var_a ? var_a->localofs : 0;
	statement->b = var_b ? var_b->localofs : 0;

	if ( ( op->type_c == &def_void ) || op->right_associative ) {
		var_c = NULL;
		statement->c = 0;
	} else {
		if ( program->numpr_globals + 3 > MAX_REGS ) {
			lexer.ParseError( "Exceeded max script variables." );
		}

		var_c = new def_t;
		var_c->localofs = var_c->ofs = program->numpr_globals;
		var_c->type = op->type_c->type;
		var_c->name = resultstring;
		program->def_tail->next = var_c;
		program->def_tail = var_c;
		statement->c = program->numpr_globals;
		program->pr_global_defs[program->numpr_globals] = var_c;

		if ( var_c->type == &type_string ) {
			val.vector[1] = val.vector[2] = 0;
			val.string = program->CopyString( NULL );
			memcpy( &program->pr_globals[var_c->ofs], &val, 4 * type_size[var_c->type->type] );
		}

		program->numpr_globals += type_size[op->type_c->type->type];
	}

	if ( op->right_associative ) {
		return var_a;
	}

	return var_c;
}

def_t *Compiler::Term( void ) {
	def_t *e;
	int    op;

	if ( lexer.Check( "!" ) ) {
		e = Expression( 5 );
		switch ( e->type->type ) {
		case ev_float:
			op = OP_NOT_F;
			break;

		case ev_string:
			op = OP_NOT_S;
			break;

		case ev_entity:
			op = OP_NOT_ENT;
			break;

		case ev_vector:
			op = OP_NOT_V;
			break;

		case ev_function:
			op = OP_NOT_FNC;
			break;

		default:
			lexer.ParseError( "type mismatch for !" );
			op = OP_NOT_FNC;
			break;
		}

		return Statement( &pr_opcodes[op], e, NULL );
	}

	if ( lexer.Check( "(" ) ) {
		e = Expression( 7 );
		lexer.Expect( ")" );
		return e;
	}

	return ParseValue();
}

def_t *Compiler::Expression( int priority ) {
	opcode_t   *op, *oldop;
	def_t      *e, *e2;
	etype_t     type_a, type_b;
	def_t      *def;
	const char *name;

	if ( priority == 0 ) {
		return Term();
	}

	e = Expression( priority - 1 );

	while ( 1 ) {
		if ( priority == 2 ) {
			if ( lexer.Check( "(" ) ) {
				return ParseFunctionCall( e );
			}

			if ( ( e->type->type == ev_entity || ( e->type->type == ev_void && e->ofs < 6 ) ) && lexer.Check( "." ) ) {
				if ( lexer.token_type != tt_name ) {
					lexer.ParseError( "Expecting function call" );
				}

				name = lexer.ParseName();
				def = program->GetDef( NULL, name, scope, false, &lexer );
				if ( !def ) {
					lexer.ParseError( "Unknown value \"%s\"", name );
				} else if ( def->type->type != ev_function ) {
					lexer.ParseError( "\"%s\" is not a valid function name", name );
				}

				return ParseObjectCall( def, e );
			}
		}

		for ( op = pr_opcodes; op->name; op++ ) {
			if ( op->priority != priority ) {
				continue;
			}

			if ( !lexer.Check( op->name ) ) {
				continue;
			}

			if ( op->type_b == &def_void ) {
				return Statement( op, e, NULL );
			}

			if ( op->right_associative ) {
				e2 = Expression( priority );
			} else {
				e2 = Expression( priority - 1 );
			}

			type_a = e->type->type;
			type_b = e2->type->type;

			oldop = op;
			while ( type_a != op->type_a->type->type || type_b != op->type_b->type->type ) {
				op++;
				if ( !op->name || strcmp( op->name, oldop->name ) ) {
					lexer.ParseError( "type mismatch for %s", oldop->name );
				}
			}

			if ( op->right_associative ) {
				e = Statement( op, e2, e );
			} else {
				e = Statement( op, e, e2 );
			}

			break;
		}

		if ( !op->name ) {
			break;
		}
	}

	return e;
}

type_t *Compiler::ParseFunction( type_t *type, char ( *parm_names )[64], int *numparms ) {
	type_t newtype( ev_function, NULL );

	memset( &newtype, 0, sizeof( newtype ) );
	newtype.type = ev_function;
	newtype.aux_type = type;
	newtype.num_parms = 0;
	newtype.min_parms = -1;
	if ( !lexer.Check( ")" ) ) {
		if ( lexer.Check( "..." ) ) {
			newtype.num_parms = -1;
		} else {
			do {
				if ( newtype.num_parms >= MAX_PARMS ) {
					lexer.ParseError( "Too many arguments for function call." );
				}

				type = lexer.ParseType();
				strcpy( parm_names[newtype.num_parms], lexer.ParseName() );
				newtype.parm_types[newtype.num_parms] = type;
				newtype.num_parms++;
			} while ( lexer.Check( "," ) );
		}

		lexer.Expect( ")" );
	}

	if ( numparms ) {
		*numparms = newtype.num_parms;
	}

	return program->FindType( &newtype );
}

def_t *Compiler::ParseImmediate( void ) {
	def_t *cn;

	for ( cn = program->def_head.next; cn; cn = cn->next ) {
		if ( cn->initialized != 2 ) {
			continue;
		}

		if ( cn->type != lexer.immediate_type ) {
			continue;
		}

		if ( lexer.immediate_type == &type_entity ) {
			if ( program->getInteger( cn->ofs ) == lexer.immediate_int ) {
				lexer.Lex();
				return cn;
			}
		} else if ( lexer.immediate_type == &type_string ) {
			if ( !strcmp( program->getString( cn->ofs ), lexer.immediate_string ) ) {
				lexer.Lex();
				return cn;
			}
		} else if ( lexer.immediate_type == &type_float ) {
			if ( program->GetFloat( cn->ofs ) == lexer.immediate_float[0] ) {
				lexer.Lex();
				return cn;
			}
		} else if ( lexer.immediate_type == &type_vector ) {
			if ( ( program->GetFloat( cn->ofs ) == lexer.immediate_float[0] ) &&
				( program->GetFloat( cn->ofs + 1 ) == lexer.immediate_float[1] ) &&
				( program->GetFloat( cn->ofs + 2 ) == lexer.immediate_float[2] ) ) {
				lexer.Lex();
				return cn;
			}
		} else {
			lexer.ParseError( "weird immediate type" );
		}
	}

	if ( program->numpr_globals + 3 > MAX_REGS ) {
		lexer.ParseError( "Exceeded max script variables." );
	}

	cn = new def_t;
	cn->next = NULL;
	program->def_tail->next = cn;
	program->def_tail = cn;
	cn->type = lexer.immediate_type;
	cn->name = immediatestring;
	cn->initialized = 2;
	cn->scope = NULL;
	cn->localofs = cn->ofs = program->numpr_globals;
	program->pr_global_defs[cn->ofs] = cn;
	program->numpr_globals += type_size[lexer.immediate_type->type];

	if ( lexer.immediate_type == &type_string ) {
		lexer.immediate_int = program->CopyString( lexer.immediate_string );
	}

	memcpy( &program->pr_globals[cn->ofs], &lexer.immediate_int, 4 * type_size[lexer.immediate_type->type] );
	lexer.Lex();

	return cn;
}

def_t *Compiler::ParseFunctionCall( def_t *func ) {
	def_t        *e;
	int           arg;
	int           parmsize;
	type_t       *t;
	opcode_t     *op;
	dstatement_t *st;

	t = func->type;
	if ( t->type != ev_function ) {
		lexer.ParseError( "not a function" );
	}

	arg = 0;
	parmsize = 0;
	if ( !lexer.Check( ")" ) ) {
		do {
			if ( ( t->num_parms != -1 ) && ( arg >= t->num_parms ) ) {
				lexer.ParseError( "too many parameters" );
			}

			e = Expression( 7 );
			if ( ( t->num_parms != -1 ) && ( e->type != t->parm_types[arg] ) ) {
				if ( ( t->parm_types[arg]->type != ev_string ) || ( e->type->type != ev_float ) ) {
					lexer.ParseError( "type mismatch on parm %i", arg + 1 );
				}
			}

			switch ( e->type->type ) {
			case ev_string:
				op = &pr_opcodes[OP_PUSH_S];
				break;

			case ev_float:
				if ( t->parm_types[arg]->type == ev_string ) {
					op = &pr_opcodes[OP_PUSH_FTOS];
				} else {
					op = &pr_opcodes[OP_PUSH_F];
				}
				break;

			case ev_vector:
				op = &pr_opcodes[OP_PUSH_V];
				break;

			case ev_entity:
				op = &pr_opcodes[OP_PUSH_ENT];
				break;

			case ev_function:
				op = &pr_opcodes[OP_PUSH_FNC];
				break;

			default:
				op = NULL;
				lexer.ParseError( "No appropriate operator for storing type '%s'", e->type->def->name.c_str() );
			}

			parmsize += type_size[e->type->type];
			Statement( op, e, NULL );
			arg++;
		} while ( lexer.Check( "," ) );

		if ( ( t->num_parms != -1 ) && ( arg < t->min_parms ) ) {
			lexer.ParseError( "too few parameters" );
		}

		lexer.Expect( ")" );
	}

	if ( ( t->num_parms != -1 ) && ( arg < t->min_parms ) ) {
		lexer.ParseError( "too few parameters" );
	}

	if ( arg > MAX_PARMS ) {
		lexer.ParseError( "More than %d parameters", MAX_PARMS );
	}

	st = &program->statements[program->numstatements];
	if ( lexer.threadCall ) {
		if ( func->initialized && program->functions[program->getFunction( func->ofs )].eventnum ) {
			lexer.ParseError( "Built-in functions cannot be called as threads" );
		}

		Statement( &pr_opcodes[OP_THREAD], func, NULL );
		lexer.threadCall = false;
		def_ret.type = &type_float;
	} else {
		Statement( &pr_opcodes[OP_CALL], func, NULL );
		def_ret.type = t->aux_type;
	}

	st->b = parmsize;
	return &def_ret;
}

def_t *Compiler::ParseObjectCall( def_t *func, def_t *obj ) {
	def_t        *e;
	int           arg;
	int           parmsize;
	type_t       *t;
	opcode_t     *op;
	dstatement_t *st;

	t = func->type;
	if ( t->type != ev_function ) {
		lexer.ParseError( "not a function" );
	}

	lexer.Check( "(" );
	arg = 0;
	parmsize = 0;
	if ( !lexer.Check( ")" ) ) {
		do {
			if ( ( t->num_parms != -1 ) && ( arg >= t->num_parms ) ) {
				lexer.ParseError( "too many parameters" );
			}

			e = Expression( 7 );
			if ( ( t->num_parms != -1 ) && ( e->type != t->parm_types[arg] ) ) {
				if ( ( t->parm_types[arg]->type != ev_string ) || ( e->type->type != ev_float ) ) {
					lexer.ParseError( "type mismatch on parm %i", arg + 1 );
				}
			}

			switch ( e->type->type ) {
			case ev_string:
				op = &pr_opcodes[OP_PUSH_S];
				break;

			case ev_float:
				if ( t->parm_types[arg]->type == ev_string ) {
					op = &pr_opcodes[OP_PUSH_FTOS];
				} else {
					op = &pr_opcodes[OP_PUSH_F];
				}
				break;

			case ev_vector:
				op = &pr_opcodes[OP_PUSH_V];
				break;

			case ev_entity:
				op = &pr_opcodes[OP_PUSH_ENT];
				break;

			case ev_function:
				op = &pr_opcodes[OP_PUSH_FNC];
				break;

			default:
				op = NULL;
				lexer.ParseError( "No appropriate operator for storing type '%s'", e->type->def->name.c_str() );
			}

			parmsize += type_size[e->type->type];
			Statement( op, e, NULL );
			arg++;
		} while ( lexer.Check( "," ) );

		if ( ( t->num_parms != -1 ) && ( arg < t->min_parms ) ) {
			lexer.ParseError( "too few parameters" );
		}

		lexer.Expect( ")" );
	}

	if ( ( t->num_parms != -1 ) && ( arg < t->min_parms ) ) {
		lexer.ParseError( "too few parameters" );
	}

	if ( arg > MAX_PARMS ) {
		lexer.ParseError( "More than %d parameters", MAX_PARMS );
	}

	st = &program->statements[program->numstatements];
	Statement( &pr_opcodes[OP_CALL_OBJ], func, obj );
	st->c = parmsize;
	def_ret.type = t->aux_type;
	return &def_ret;
}

void Compiler::ParseVariableDef( type_t *type, const char *name ) {
	def_t *def;
	eval_t val;

	def = program->GetDef( type, name, scope, true, &lexer );
	if ( lexer.Check( "=" ) ) {
		if ( def->initialized ) {
			lexer.ParseError( "%s redeclared", name );
		}

		if ( lexer.immediate_type != type ) {
			lexer.ParseError( "wrong immediate type for %s", name );
		}

		def->initialized = 1;
		if ( type == &type_string ) {
			lexer.immediate_int = program->CopyString( lexer.immediate_string );
		}

		memcpy( &program->pr_globals[def->ofs], &lexer.immediate_int, 4 * type_size[lexer.immediate_type->type] );
		lexer.Lex();
	} else if ( type == &type_string ) {
		val.vector[2] = 0;
		val.vector[1] = 0;
		val.string = program->CopyString( NULL );
		memcpy( &program->pr_globals[def->ofs], &val, 4 * type_size[type->type] );
	}
}

def_t *Compiler::ParseValue( void ) {
	def_t *d;
	char  *name;

	if ( lexer.token_type == tt_immediate ) {
		return ParseImmediate();
	}

	if ( lexer.Check( "thread" ) ) {
		lexer.threadCall = true;
	}

	name = lexer.ParseName();

	d = program->GetDef( NULL, name, scope, false, &lexer );
	if ( !d ) {
		lexer.ParseError( "Unknown value \"%s\"", name );
	}

	return d;
}

void Compiler::ParseStatement( void ) {
	def_t        *e;
	dstatement_t *patch1;
	dstatement_t *patch2;
	dstatement_t *patch3;
	dstatement_t *patch4;
	opcode_t     *op;
	int           type_a;
	int           type_b;

	if ( lexer.Check( "{" ) ) {
		do {
			ParseStatement();
		} while ( !lexer.Check( "}" ) );

		return;
	}

	if ( lexer.Check( "return" ) ) {
		if ( lexer.Check( ";" ) ) {
			if ( scope->type->aux_type->type ) {
				lexer.ParseError( "expecting return value" );
			}

			Statement( &pr_opcodes[OP_RETURN], NULL, NULL );
			return;
		}

		e = Expression( 7 );
		lexer.Expect( ";" );

		type_a = e->type->type;
		type_b = scope->type->aux_type->type;
		if ( type_a == type_b ) {
			Statement( &pr_opcodes[OP_RETURN], e, NULL );
			return;
		}

		for ( op = pr_opcodes; op->name; op++ ) {
			if ( !strcmp( op->name, "=" ) ) {
				break;
			}
		}

		while ( ( type_a != op->type_a->type->type ) || ( type_b != op->type_b->type->type ) ) {
			op++;
			if ( !op->name || strcmp( op->name, "=" ) ) {
				lexer.ParseError( "type mismatch for return value" );
			}
		}

		def_ret.type = scope->type->aux_type;
		Statement( op, e, &def_ret );
		Statement( &pr_opcodes[OP_RETURN], NULL, NULL );
		return;
	}

	if ( lexer.Check( "while" ) ) {
		lexer.Expect( "(" );
		patch2 = &program->statements[program->numstatements];
		e = Expression( 7 );
		lexer.Expect( ")" );
		patch1 = &program->statements[program->numstatements];
		Statement( &pr_opcodes[OP_IFNOT], e, NULL );
		ParseStatement();
		junkdef.localofs = junkdef.ofs = patch2 - &program->statements[program->numstatements];
		Statement( &pr_opcodes[OP_GOTO], &junkdef, NULL );
		patch1->b = &program->statements[program->numstatements] - patch1;
		return;
	}

	if ( lexer.Check( "for" ) ) {
		lexer.Expect( "(" );
		if ( !lexer.Check( ";" ) ) {
			do {
				Expression( 7 );
			} while ( lexer.Check( "," ) );

			lexer.Expect( ";" );
		}

		patch2 = &program->statements[program->numstatements];
		e = Expression( 7 );
		lexer.Expect( ";" );
		patch1 = &program->statements[program->numstatements];
		Statement( &pr_opcodes[OP_IFNOT], e, NULL );

		if ( !lexer.Check( ")" ) ) {
			patch3 = &program->statements[program->numstatements];
			Statement( &pr_opcodes[OP_IF], e, NULL );
			patch4 = patch2;
			patch2 = &program->statements[program->numstatements];
			do {
				Expression( 7 );
			} while ( lexer.Check( "," ) );

			lexer.Expect( ")" );
			junkdef.localofs = junkdef.ofs = patch4 - &program->statements[program->numstatements];
			Statement( &pr_opcodes[OP_GOTO], &junkdef, NULL );
			patch3->b = &program->statements[program->numstatements] - patch3;
		}

		ParseStatement();
		junkdef.localofs = junkdef.ofs = patch2 - &program->statements[program->numstatements];
		Statement( &pr_opcodes[OP_GOTO], &junkdef, NULL );
		patch1->b = &program->statements[program->numstatements] - patch1;
		return;
	}

	if ( lexer.Check( "do" ) ) {
		patch1 = &program->statements[program->numstatements];
		ParseStatement();
		lexer.Expect( "while" );
		lexer.Expect( "(" );
		e = Expression( 7 );
		lexer.Expect( ")" );
		lexer.Expect( ";" );
		junkdef.localofs = junkdef.ofs = patch1 - &program->statements[program->numstatements];
		Statement( &pr_opcodes[OP_IF], e, &junkdef );
		return;
	}

	if ( lexer.CheckType() ) {
		ParseDefs();
		program->locals_end = program->numpr_globals;
		return;
	}

	if ( lexer.Check( "if" ) ) {
		lexer.Expect( "(" );
		e = Expression( 7 );
		lexer.Expect( ")" );

		patch1 = &program->statements[program->numstatements];
		Statement( &pr_opcodes[OP_IFNOT], e, NULL );

		ParseStatement();

		if ( lexer.Check( "else" ) ) {
			patch2 = &program->statements[program->numstatements];
			Statement( &pr_opcodes[OP_GOTO], NULL, NULL );
			patch1->b = &program->statements[program->numstatements] - patch1;
			ParseStatement();
			patch2->a = &program->statements[program->numstatements] - patch2;
		} else {
			patch1->b = &program->statements[program->numstatements] - patch1;
		}

		return;
	}

	Expression( 7 );
	lexer.Expect( ";" );
}

function_t *Compiler::ParseImmediateStatements( function_t *f, type_t *type, char ( *parm_names )[64], int numparms ) {
	int    i;
	def_t *defs[MAX_PARMS];

	for ( i = 0; i < numparms; i++ ) {
		defs[i] = program->GetDef( type->parm_types[i], parm_names[i], scope, true, &lexer );
		f->parm_ofs[i] = defs[i]->ofs;
		if ( ( i > 0 ) && ( f->parm_ofs[i] < f->parm_ofs[i - 1] ) ) {
			gi.Error( ERR_DROP, "bad parm order" );
		}
	}

	f->code = program->numstatements;

	while ( !lexer.Check( "}" ) ) {
		ParseStatement();
	}

	Statement( pr_opcodes, NULL, NULL );
	return f;
}

void Compiler::ParseFunctionDef( type_t *type, const char *name ) {
	def_t       *def;
	type_t      *ftype;
	int          numparms;
	function_t   f;
	function_t   tmp;
	char         parm_names[MAX_PARMS][64];
	dfunction_t *func;
	int          i;

	if ( scope ) {
		lexer.ParseError( "Functions must be global" );
	}

	ftype = ParseFunction( type, parm_names, &numparms );
	def = program->GetDef( ftype, name, NULL, true, &lexer );

	if ( !lexer.Check( "{" ) ) {
		lexer.Expect( ";" );
		return;
	}

	if ( def->initialized ) {
		lexer.ParseError( "%s redeclared", name );
	}

	program->locals_start = program->numpr_globals;
	program->locals_end = program->numpr_globals;
	scope = def;
	f = *ParseImmediateStatements( &tmp, ftype, parm_names, numparms );
	scope = NULL;
	program->locals_end = program->numpr_globals;
	def->initialized = 1;

	if ( program->numfunctions >= MAX_FUNCTIONS ) {
		lexer.ParseError( "Exceeded max functions." );
		gi.Error( ERR_DROP, "Compile failed." );
	}

	program->setFunction( def->ofs, program->numfunctions );
	func = &program->functions[program->numfunctions++];
	func->eventnum = 0;
	func->first_statement = f.code;
	func->s_name = def->name;
	func->s_file = program->s_file;
	func->maxparms = def->type->num_parms;
	func->numparms = def->type->min_parms;
	func->locals = program->locals_end - program->locals_start;
	func->parm_start = program->locals_start;
	func->parm_total = 0;
	for ( i = 0; i < func->maxparms; i++ ) {
		func->parm_size[i] = type_size[def->type->parm_types[i]->type];
		func->parm_total += func->parm_size[i];
	}

	program->locals_start = program->locals_end;
}

void Compiler::ParseDefs( void ) {
	str     name;
	type_t *type;

	if ( lexer.token_type == tt_preprocessor ) {
		if ( lexer.Check( "#include" ) ) {
			if ( scope ) {
				lexer.ParseError( "#include can only be used globally." );
			}

			if ( ( lexer.token_type != tt_immediate ) || ( lexer.immediate_type != &type_string ) ) {
				lexer.ParseError( "Expected quoted filename" );
			}

			program->Compile( lexer.immediate_string );
			lexer.Lex();
			return;
		} else {
			lexer.ParseError( "Unknown preprocessor command" );
		}
	} else {
		type = lexer.ParseType();
		name = lexer.ParseName();
		if ( lexer.Check( "(" ) ) {
			ParseFunctionDef( type, name.c_str() );
		} else {
			ParseVariableDef( type, name.c_str() );
			while ( lexer.Check( "," ) ) {
				name = lexer.ParseName();
				ParseVariableDef( type, name.c_str() );
			}

			lexer.Expect( ";" );
		}
	}
}

bool Compiler::CompileFile( char *text, const char *filename, int index ) {
	lexer.fileIndex = index;
	lexer.threadCall = false;
	def_ret.ofs = OFS_RETURN;
	def_ret.localofs = OFS_RETURN;
	lexer.SetSource( text );
	lexer.Lex();
	while ( lexer.token_type != tt_eof ) {
		try {
			scope = NULL;
			ParseDefs();
			gi.UpdateLoadingScreen();
		} catch ( ... ) {
			program->pr_error_count++;
			if ( program->pr_error_count > 10 ) {
				break;
			}

			if ( scope ) {
				lexer.SkipOutOfFunction();
			} else {
				lexer.SkipToSemicolon();
			}
		}
	}

	return program->pr_error_count == 0;
}
