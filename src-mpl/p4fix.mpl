# Corrections to procedures stored in p4.m, read right after it.  Kept as text
# so that any Maple version can load it.  Generated from type.tex and
# blowup.tex (see src-mpl/README.md): change those, not this file.

center_manifold := proc( g, n, stable )
    local vf1, vf2, h1, h2, k, L2, sep, _y, lambda, ok, n1, dx, b, m, am, stype, stable2, cap, settled;
    global test_sep;

    if rounded then vf1 := evalf(g[1]); vf2 := evalf(g[2]); else vf1 := g[1]; vf2 := g[2]; fi;
    L2 := coeff(collect(subs(x=0,g[2]),y),y,1);
    sep := 0; cap := max( n, 40 );
    for k from 2 to cap do
        lambda := - coeff(collect( subs(y=0,vf2),x),x,k) / L2;
        if not rounded and user_simplify then lambda := user_simplifycmd(lambda) fi;
        h1 := expand( subs( y=_y+lambda*x^k,vf1) );
        h2 := expand( subs( y=_y+lambda*x^k,vf2) - lambda*k*x^(k-1)*h1);
        vf1 := subs( _y=y, h1 );
        vf2 := subs( _y=y, h2 );
        sep := sep + lambda*x^k;
        if k >= n then
            dx := optimizepolynomial1( subs( y=0, vf1 ), x );
            # with the manifold known up to x^k, dx is exact up to x^(k+1)
            settled := evalb( dx <> 0 and ldegree(dx,x) <= k+1 );
            if settled then break fi
        fi
    od;
    n1 := min( k, cap ); # order reached, which the separatrix test extends
    if not settled then
        writef( "WARNING: no term of the flow on the center manifold up to order %a; the type of this point is not reliable.\n", cap+1 );
        openfile( result_file );
        writef( "WARNING: no term of the flow on the center manifold up to order %a; the type of this point is not reliable.\n", cap+1 );
        openfile( terminal );
    fi;
    # calculate type
    b := first_term(dx,x);
    m := degree(b,x);
    am := evalf(subs(x=1,b));
    if type(m,even) then
        if am >= 0 then if stable=0 then stype := 1 else stype := 2 fi;  # saddle-node
        else if stable=0 then stype := 3 else stype := 4; fi fi # saddle-node
    else
        if am >= 0 then if stable=0 then stype := 5 else stype := 6 fi
        else if stable=0 then stype := 7 else stype := 8 fi fi
    fi;

    # Test separatrice for x = 0...2*epsilon
    if test_sep then
        if member(stype,{2,6}) then stable2:=0 else stable2:=1; fi;
        if member(stype,{2,6,3,7}) then
            writef( "Testing center separatrix for x > 0\n" );
            ok := separatrice_test( sep, g, n1, stable2, 1 );
            while not(ok) and n1 < max_level do
                n1 := n1 + 1;
                if n1 >= numeric_level then
                    if n1 = numeric_level then vf1 := evalf(vf1); vf2 := evalf(vf2) fi;
                    lambda := evalf( -coeff(collect( subs(y=0,vf2),x),x,n1) / L2 );
                    h1 := expand( subs( y=_y+lambda*x^n1,vf1) );
                    h2 := expand( subs( y=_y+lambda*x^n1,vf2) - lambda*n1*x^(n1-1)*h1);
                    vf1 := subs( _y=y, h1 );
                    vf2 := subs( _y=y, h2 );
                    sep := sep + lambda*x^n1;
                else
                    lambda := - coeff(collect( subs(y=0,vf2),x),x,n1) / L2;
                    if not rounded and user_simplify then lambda := user_simplifycmd(lambda) fi;
                    h1 := expand( subs( y=_y+lambda*x^n1,vf1) );
                    h2 := expand( subs( y=_y+lambda*x^n1,vf2) - lambda*n1*x^(n1-1)*h1);
                    vf1 := subs( _y=y, h1 );
                    vf2 := subs( _y=y, h2 );
                    sep := sep + lambda*x^n1;
                fi;
                ok := separatrice_test( sep, g, n1, stable2, 1 );
            od;
        end if;
    fi;

    # Test separatrice for x=-2epsilon..0

    if test_sep then
        if member( stype,{4,6}) then stable2:=0 else stable2:=1; fi;
        if member( stype,{4,6,1,7}) then
            writef( "Testing center separatrix for x < 0\n" );
            ok := separatrice_test( sep, g, n1, stable2, -1 );
            while not(ok) and n1 < max_level do
                n1 := n1 + 1;
                if n1 >= numeric_level then if n1 = numeric_level then vf1 := evalf(vf1); vf2 := evalf(vf2) fi;
                    lambda := evalf( -coeff(collect( subs(y=0,vf2),x),x,n1) / L2 );
                    h1 := expand( subs( y=_y+lambda*x^n1,vf1) );
                    h2 := expand( subs( y=_y+lambda*x^n1,vf2) - lambda*n1*x^(n1-1)*h1);
                    vf1 := subs( _y=y, h1 );
                    vf2 := subs( _y=y, h2 );
                    sep := sep + lambda*x^n1;
                else
                    lambda := -coeff(collect( subs(y=0,vf2),x),x,n1) / L2;
                    if not rounded and user_simplify then lambda := user_simplifycmd(lambda) fi;
                    h1 := expand( subs( y=_y+lambda*x^n1,vf1) );
                    h2 := expand( subs( y=_y+lambda*x^n1,vf2) - lambda*n1*x^(n1-1)*h1);
                    vf1 := subs( _y=y, h1 );
                    vf2 := subs( _y=y, h2 );
                    sep := sep + lambda*x^n1;
                fi;
                ok := separatrice_test( sep, g, n1, stable2, 1 );
            od;
        end if;
     end if;

    dx := optimizepolynomial1( subs( y=0, vf1 ), x );
    [subs( x=t, sep ), dx, stype ];
end:

center_manifold_blow_up := proc( g, n )
    local vf1, vf2, h1, h2, k, L2, sep, _y, lambda, ok, n1, dx, b, m, am, cap, settled;

    if rounded then vf1 := evalf(g[1]); vf2 := evalf(g[2]); else vf1 := g[1]; vf2 := g[2]; fi;
    L2 := coeff(collect(subs(x=0,g[2]),y),y,1);
    sep := 0; cap := max( n, 40 );
    for k from 2 to cap do
        lambda := - coeff(collect( subs(y=0,vf2),x),x,k) / L2;
        if not rounded and user_simplify then lambda := user_simplifycmd(lambda) fi;
        h1 := expand( subs( y=_y+lambda*x^k,vf1) );
        h2 := expand( subs( y=_y+lambda*x^k,vf2) - lambda*k*x^(k-1)*h1);
        vf1 := subs( _y=y, h1 );
        vf2 := subs( _y=y, h2 );
        sep := sep + lambda*x^k;
        if k >= n then
            dx := optimizepolynomial1( subs( y=0, vf1 ), x );
            # with the manifold known up to x^k, dx is exact up to x^(k+1)
            settled := evalb( dx <> 0 and ldegree(dx,x) <= k+1 );
            if settled then break fi
        fi
    od;
    if not settled then
        writef( "WARNING: no term of the flow on the center manifold up to order %a; the type of this point is not reliable.\n", cap+1 );
        openfile( result_file );
        writef( "WARNING: no term of the flow on the center manifold up to order %a; the type of this point is not reliable.\n", cap+1 );
        openfile( terminal );
    fi;
    [ sep, dx, first_term(dx,x) ];
end:

blowing_up2 := proc( vf, pt, lvl, transformations, xpos, sing )
    local vf2, n_d, g1, q_degree, trf, z;

    if save_all then openfile( terminal, result_file ) end if;
    writef( "Blowing up level %d\n", lvl );
    writef( "------------------\n" );
    writef( "blowing up %a in point (0,%a)\n", vf, pt );

    if reduce_nneq( pt, 0 ) then
        vf2 := translation( vf, x, y, 0, pt );
        writef( "moving (0,%a) to the origin\n", pt );
        writef( "new vector field %a\n", vf2 );
    else
        vf2 := vf
    end if;

    n_d := newton_diagram( vf2 );
    g1 := GAMMA_1( n_d );
    q_degree := quasi_degree( g1 );

    writef( "Newton diagram %a\n", n_d );
    writef( "[alpha,beta,degree]=%a\n", q_degree );

    openfile( terminal );

    #first we blow up in the negative y-direction if xpos=1
    #else we blow up in the positive y-direction
    #we have to know what happens in the corner
    #only in the case that {X=0} is not a line of singularities

    if sing=false then
        if xpos=1 then
            trf := [0,pt,1,-1,1,q_degree[1],0,q_degree[2],q_degree[3]];
            blowing_upy2( vf2, q_degree, -1, [ op(transformations), trf ], xpos, false )
        else
            trf := [0,pt,1,1,1,q_degree[1],0,q_degree[2],q_degree[3]];
            blowing_upy2( vf2, q_degree, 1, [ op(transformations), trf ], xpos, false )
        end if
    else
        if xpos=1 then
            trf := [0,pt,1,-1,1,q_degree[1],0,q_degree[2],q_degree[3]];
            blowing_upy2( vf2, q_degree, -1, [ op(transformations), trf ], xpos, true )
        else
            trf := [0,pt,1,1,1,q_degree[1],0,q_degree[2],q_degree[3]];
            blowing_upy2( vf2, q_degree, 1, [ op(transformations), trf ], xpos, true )
        end if
    end if;
    if save_all then openfile( terminal, result_file ) end if;
    writef( "blowing up in the positive x direction\n" );
    z := blow_upx( vf2, q_degree, 1, x, y );
    writef( "blowing up vector field %a\n", z[1] );
    openfile( terminal );

    trf := [0,pt,1,1,q_degree[1],0,q_degree[2],1,q_degree[3]];
    sing_eigenv( z, 1, lvl, [ op(transformations), trf ], xpos );

    #now we blow up in the positive y direction if xpos=1
    #else we blow up in the negative y direction

    if sing=false then
        if xpos=1 then
            trf := [0,pt,1,1,1,q_degree[1],0,q_degree[2],q_degree[3]];
            blowing_upy2( vf2, q_degree, 1, [ op(transformations), trf ], xpos, false )
        else
            trf := [0,pt,1,-1,1,q_degree[1],0,q_degree[2],q_degree[3]];
            blowing_upy2( vf2, q_degree, -1, [ op(transformations), trf ], xpos, false )
        end if;
    else
        if xpos=1 then
            trf := [0,pt,1,1,1,q_degree[1],0,q_degree[2],q_degree[3]];
            blowing_upy2( vf2, q_degree, 1, [ op(transformations), trf ], xpos, true )
        else
            trf := [0,pt,1,-1,1,q_degree[1],0,q_degree[2],q_degree[3]];
            blowing_upy2( vf2, q_degree, -1, [ op(transformations), trf ], xpos, true )
        end if;
    end if;
    if save_all then openfile( terminal, result_file ) end if;
    writef( "---------------------------------------\n" );
    writef( "Back to level %d\n",lvl-1 );
    openfile( terminal );
end proc:
