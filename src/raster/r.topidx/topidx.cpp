#include "local_proto.h"

#include <vector>

int	natb;


void
initialize(void)
{
	int	i,j;

	natb=0;
	for(i=0;i<cellhd.rows;i++){
		for(j=0;j<cellhd.cols;j++){
			a[i][j]=cellhd.ns_res*cellhd.ew_res;
			if(IScvNULL(i,j)){
				natb++;
				G_set_d_null_value(&atbv(i,j),1);
			}else{
				atbv(i,j)=-10.0;
			}
		}
	}
}


void
atanb(void)
{
	int	i,j,k,snatb;
	int	iter,ncells,nroute,nslp;
	double	sum,route[9],tanB[9],dx,dx1,dx2,sumtb,C;
	const std::size_t width = cellhd.cols;
	std::vector<unsigned char> processed(width * cellhd.rows);
	const auto cell_index = [width](int row, int col) {
		return row * width + col;
	};
	int	nsink;

	dx     = cellhd.ew_res;
	dx1    = 1 / dx;
	dx2    = 1 / (1.414 * dx);
	ncells = cellhd.rows * cellhd.cols;
	snatb  = natb;

	fprintf(stderr,"Calculating:");

	nsink = 0;
	for(iter=1;natb<ncells;iter++){
/*
		for(i=0;i<80;i++)
			fprintf(stderr,"\b");
		fprintf(stderr,"Iteration: %d",iter);
*/
		G_percent(natb-snatb, ncells-snatb, 1);
		for(i=0;i<cellhd.rows;i++){
			for(j=0;j<cellhd.cols;j++){
				/* skip null values */
				if(IScvNULL(i,j))
					continue;

				/* skip squares already done */
				if(processed[cell_index(i,j)])
					continue;

				/* check the 8 possible flow directions for
				 * upslope elements without an atb value
				 */
				if(i>0){
					if(j>0 &&
					   !IScvNULL(i-1,j-1) && cv(i-1,j-1)>cv(i,j) &&
					   !processed[cell_index(i-1,j-1)])
						continue;

					if(!IScvNULL(i-1,j) && cv(i-1,j)>cv(i,j) &&
					   !processed[cell_index(i-1,j)])
						continue;

					if(j+1<cellhd.cols &&
					   !IScvNULL(i-1,j+1) && cv(i-1,j+1)>cv(i,j) &&
					   !processed[cell_index(i-1,j+1)])
						continue;
				}
				if(j>0 &&
				   !IScvNULL(i,j-1) && cv(i,j-1)>cv(i,j) &&
					   !processed[cell_index(i,j-1)])
					continue;
				if(j+1<cellhd.cols &&
				   !IScvNULL(i,j+1) && cv(i,j+1)>cv(i,j) &&
					   !processed[cell_index(i,j+1)])
					continue;
				if(i+1<cellhd.rows){
					if(j>0 &&
					   !IScvNULL(i+1,j-1) && cv(i+1,j-1)>cv(i,j) &&
					   !processed[cell_index(i+1,j-1)])
						continue;
					if(!IScvNULL(i+1,j) && cv(i+1,j)>cv(i,j) &&
					   !processed[cell_index(i+1,j)])
						continue;
					if(j+1<cellhd.cols &&
					   !IScvNULL(i+1,j+1) && cv(i+1,j+1)>cv(i,j) &&
					   !processed[cell_index(i+1,j+1)])
						continue;
				}
				/* find the outflow directions and calculate
				 * the sum of weights
				 */
				sum=0.0;
				for(k=0;k<9;k++)
					route[k]=0.0;
				nroute=0;
				if(i>0){
					if(j>0 &&
					   !IScvNULL(i-1,j-1) &&
					   cv(i,j)-cv(i-1,j-1)>ZERO){
						tanB[0]=(cv(i,j)-cv(i-1,j-1))*
									dx2;
						route[0]=0.354*dx*tanB[0];
						sum+=route[0];
						nroute++;
					}
					if(!IScvNULL(i-1,j) &&
					   cv(i,j)-cv(i-1,j)>ZERO){
						tanB[1]=(cv(i,j)-cv(i-1,j))*
									dx1;
						route[1]=0.5*dx*tanB[1];
						sum+=route[1];
						nroute++;
					}
					if(j+1<cellhd.cols &&
					   !IScvNULL(i-1,j+1) &&
					   cv(i,j)-cv(i-1,j+1)>ZERO){
						tanB[2]=(cv(i,j)-cv(i-1,j+1))*
									dx2;
						route[2]=0.354*dx*tanB[2];
						sum+=route[2];
						nroute++;
					}
				}
				if(j>0 &&
				   !IScvNULL(i,j-1) &&
				   cv(i,j)-cv(i,j-1)>ZERO){
					tanB[3]=(cv(i,j)-cv(i,j-1))*
								dx1;
					route[3]=0.5*dx*tanB[3];
					sum+=route[3];
					nroute++;
				}
				if(j+1<cellhd.cols){
					if(!IScvNULL(i,j+1) &&
					   cv(i,j)-cv(i,j+1)>ZERO){
						tanB[5]=(cv(i,j)-cv(i,j+1))*
									dx1;
						route[5]=0.5*dx*tanB[5];
						sum+=route[5];
						nroute++;
					}
				}
				if(i+1<cellhd.rows){
					if(j>0 &&
					   !IScvNULL(i+1,j-1) &&
					   cv(i,j)-cv(i+1,j-1)>ZERO){
						tanB[6]=(cv(i,j)-cv(i+1,j-1))*
									dx2;
						route[6]=0.354*dx*tanB[6];
						sum+=route[6];
						nroute++;
					}
					if(!IScvNULL(i+1,j) &&
					   cv(i,j)-cv(i+1,j)>ZERO){
						tanB[7]=(cv(i,j)-cv(i+1,j))*
									dx1;
						route[7]=0.5*dx*tanB[7];
						sum+=route[7];
						nroute++;
					}
					if(j+1<cellhd.cols &&
					   !IScvNULL(i+1,j+1) &&
					   cv(i,j)-cv(i+1,j+1)>ZERO){
						tanB[8]=(cv(i,j)-cv(i+1,j+1))*
									dx2;
						route[8]=0.354*dx*tanB[8];
						sum+=route[8];
						nroute++;
					}
				}

				if(!nroute){
					if(verbose){
						fprintf(stderr,
							"Sink or boundary node "
							"at %d, %d\n",i,j);
					}
					nsink++;
					sumtb=0.0;
					nslp=0;
					if(i>0){
						if(j>0 &&
						  !IScvNULL(i-1,j-1)){
							sumtb+=(cv(i-1,j-1)
								-cv(i,j))*dx2;
							nslp++;
						}
						if(!IScvNULL(i-1,j)){
							sumtb+=(cv(i-1,j)
								-cv(i,j))*dx1;
							nslp++;
						}
						if(j+1<cellhd.cols &&
						   !IScvNULL(i-1,j+1)){
							sumtb+=(cv(i-1,j+1)
								-cv(i,j))*dx2;
							nslp++;
						}
					}

					if(j>0 &&
					   !IScvNULL(i,j-1)){
						sumtb+=(cv(i,j-1)
							-cv(i,j))*dx1;
						nslp++;
					}
					if(j+1<cellhd.cols &&
					   !IScvNULL(i,j+1)){
						sumtb+=(cv(i,j+1)
							-cv(i,j))*dx1;
						nslp++;
					}
					if(i+1<cellhd.rows){
						if(j>0 &&
						   !IScvNULL(i+1,j-1)){
							sumtb+=(cv(i+1,j-1)
								-cv(i,j))*dx2;
							nslp++;
						}
						if(!IScvNULL(i+1,j)){
							sumtb+=(cv(i+1,j)
								-cv(i,j))*dx1;
							nslp++;
						}
						if(j+1<cellhd.cols &&
						   !IScvNULL(i+1,j+1)){
							sumtb+=(cv(i+1,j+1)
								-cv(i,j))*dx2;
							nslp++;
						}
					}

					if(nslp > 0 && sumtb/nslp>ZERO){
						atbv(i,j)=log((av(i,j)/
								(2*dx*(sumtb/nslp))));
					}else{
						G_set_d_null_value(&atbv(i,j),
									1);
					}
					processed[cell_index(i,j)] = 1;
					natb++;
					continue;
				}

				C=av(i,j)/sum;
				atbv(i,j)=log(C);
				processed[cell_index(i,j)] = 1;
				natb++;

				if(i>0){
					if(j>0){
						av(i-1,j-1)+=C*route[0];
					}
					av(i-1,j)+=C*route[1];
					if(j+1<cellhd.cols){
						av(i-1,j+1)+=C*route[2];
					}
				}
				if(j>0){
					av(i,j-1)+=C*route[3];
				}
				if(j+1<cellhd.cols){
					av(i,j+1)+=C*route[5];
				}
				if(i+1<cellhd.rows){
					if(j>0){
						av(i+1,j-1)+=C*route[6];
					}
					av(i+1,j)+=C*route[7];
					if(j+1<cellhd.cols){
						av(i+1,j+1)+=C*route[8];
					}
				}
			}
		}
	}
	G_percent(natb-snatb, ncells-snatb, 1);
	fprintf(stderr,"\nNumber of sinks or boundaries: %d\n",nsink);
}

